1. OVERVIEW
SkillBridge connects people who want to learn skills with people who can teach them, through mutual skill exchange instead of paid courses. Example: User A offers C++ and wants UI/UX; User B offers UI/UX and wants C++. The platform must recognize this and recommend each to the other.

2. STACK (mandatory)
- Backend: C++17, Drogon framework (built with SQLite3 support), CMake, REST + JSON.
- ALL business logic and ALL design patterns live in C++. React only handles presentation and API calls.
- Database: SQLite3, accessed through repository classes only.
- Libraries: jwt-cpp (JWT), libsodium crypto_pwhash_str (Argon2id password hashing), GoogleTest (unit tests). Do NOT hand-roll crypto; plain SHA-256 for passwords is forbidden.
- Frontend: React (Vite), JavaScript, Tailwind CSS, React Router, Axios.
- Target environment: Ubuntu 22.04+ (or WSL2 on Windows).
- Dependency strategy: system libraries (build tools, libsqlite3-dev, libsodium-dev, Drogon's build dependencies) via apt. Drogon built from source at a pinned stable release tag (only after libsqlite3-dev is installed, so SQLite3 support is compiled in) unless a suitable apt package is verified to exist. jwt-cpp and GoogleTest fetched with CMake FetchContent at pinned tags. Document whichever approach is finally used.
- If a dependency is unavailable, explain it and propose an alternative. Never silently replace C++.

3. ROLES
- User: register, login/logout, manage profile, manage offered/wanted skills, browse users, get matches, send/manage exchange requests, schedule sessions, review partners, report users.
- Admin: view all users, suspend/reactivate users, manage skill catalog and categories, monitor exchange requests, handle reports, view platform statistics.
- Registration always creates role 'user'. There is no endpoint that creates admins.
- Admin seeding: on startup, if no admin exists, create one from env vars SKILLBRIDGE_ADMIN_EMAIL and SKILLBRIDGE_ADMIN_PASSWORD (hashed with Argon2id). If the vars are missing, log a warning and skip.
- Suspended users cannot log in (403) and their existing tokens are rejected by the auth middleware (status is checked against the DB on each request, never trusted from the token alone).

4. DATA MODEL (SQLite)
Tables (all with integer PKs, created_at, and updated_at where relevant). All timestamps are stored as TEXT in ISO 8601 UTC (e.g. 2026-12-11T14:30:00Z). created_at defaults to the current UTC time; updated_at is set by the repositories on every UPDATE (no triggers).
- users: id, full_name, email (UNIQUE), password_hash, role ('user'|'admin'), status ('active'|'suspended'), bio, location (nullable), experience_level ('Beginner'|'Intermediate'|'Advanced'), profile_picture_path (nullable).
- skill_categories: id, name (UNIQUE). Seed: Programming, Design, Languages, Business, Marketing, Photography, Music, Other.
- skills: id, name, category_id FK. UNIQUE(name, category_id).
- user_offered_skills: id, user_id FK, skill_id FK, proficiency ('Beginner'|'Intermediate'|'Advanced'). UNIQUE(user_id, skill_id).
- user_wanted_skills: id, user_id FK, skill_id FK, desired_level ('Beginner'|'Intermediate'|'Advanced'). UNIQUE(user_id, skill_id).
- exchange_requests: id, sender_id FK, receiver_id FK, message, status ('Pending'|'Accepted'|'Rejected'|'Cancelled'|'Completed'), created_at, updated_at. CHECK(sender_id <> receiver_id).
- learning_sessions: id, exchange_request_id FK, skill_id FK, teacher_id FK, learner_id FK, scheduled_at (UTC, ISO 8601), duration_minutes (CHECK > 0), details, status ('Scheduled'|'InProgress'|'Completed'|'Cancelled'). CHECK(teacher_id <> learner_id).
- reviews: id, exchange_request_id FK, reviewer_id FK, reviewee_id FK, rating (CHECK 1..5), comment. UNIQUE(exchange_request_id, reviewer_id).
- notifications: id, user_id FK, type, title, message, related_entity_id (nullable), is_read (default 0).
- reports: id, reporter_id FK, reported_user_id FK, reason, status ('Open'|'Resolved'|'Dismissed'), admin_note (nullable). CHECK(reporter_id <> reported_user_id).
Use CHECK constraints for every enumerated string column. Add indexes on all foreign keys and on exchange_requests(sender_id, receiver_id, status).
PRAGMA foreign_keys = ON must be in schema.sql AND executed by the application on every connection it opens. The app uses a single SQLite connection (pool size 1) to avoid "database is locked" errors.

5. BUSINESS RULES
- No duplicate skills per user (enforced by UNIQUE + service check returning 409).
- Exchange requests: a user cannot send a request to themselves. A new request is rejected (409) if an active request (Pending or Accepted) already exists between the same two users in EITHER direction.
- Only the receiver can accept or reject. Only the sender can cancel a Pending request. Either participant can cancel an Accepted request.
- When an Accepted request is cancelled, all of its Scheduled and InProgress sessions become Cancelled in the same transaction.
- Completion: either participant may mark an Accepted request as Completed, but only if at least one of its learning sessions has status Completed.
- Sessions can only be created for an Accepted request, only by its participants, and teacher/learner must be the two participants. Session status transitions: Scheduled -> InProgress | Cancelled; InProgress -> Completed | Cancelled; Completed and Cancelled are terminal.
- Reviews: only participants of a Completed exchange, only about the other participant, one review per reviewer per exchange. The reviewee is derived by the service (the other participant), never trusted from the client. Profiles show average rating and review count.
- Reports: any user can report another user (not themselves); admins resolve or dismiss.
- Accepting a request and its notification must run in one DB transaction (see section 7, TRANSACTIONS).

6. MATCHING (no AI APIs, pure C++)
For current user U and candidate C:
- canLearn = skills C offers that U wants.
- canTeach = skills U offers that C wants.
- MutualSkillMatchingStrategy: score = 50 * |canLearn| / |U.wanted| + 50 * |canTeach| / |C.wanted| (treat a zero denominator as 0 for that half). If either canLearn or canTeach is empty, the match is one-way: multiply the score by 0.5. Clamp to 0..100 and round to an integer.
- WeightedSkillMatchingStrategy: score = 50 * sum(weight of C's proficiency for each canLearn skill) / |U.wanted| + 50 * sum(weight of U's proficiency for each canTeach skill) / |C.wanted|, with Beginner = 1/3, Intermediate = 2/3, Advanced = 1. Same zero-denominator, one-way, clamp, and rounding rules.
- Exclude self, suspended users, admins, and candidates with score 0 from results. Sort by score descending, then by user id ascending for ties.
- Response for each match: user summary, score, canLearn list, canTeach list, isMutual flag (true only if both lists are non-empty).
- GET /api/matches/{userId} returns the match detail between the current user and that single user (404 if the user does not exist or is excluded).

7. DESIGN PATTERNS (must be used by real workflows, not demo-only)
- STRATEGY: IMatchingStrategy { virtual MatchResult computeMatch(const UserSkillProfile& me, const UserSkillProfile& candidate) const = 0; } with MutualSkillMatchingStrategy and WeightedSkillMatchingStrategy. MatchingService receives a std::shared_ptr<IMatchingStrategy> via constructor and never names a concrete strategy. The active strategy is chosen at startup from config.json ("matching_strategy": "mutual" | "weighted"); GET /api/matches?strategy=weighted may override per request through a small StrategyRegistry. An unknown strategy name returns 400.
- STATE: IExchangeState with methods accept(ctx, actorId), reject(ctx, actorId), cancel(ctx, actorId), complete(ctx, actorId), and name(). Concrete: PendingState, AcceptedState, RejectedState, CancelledState, CompletedState. Actor permission checks for each transition (receiver-only accept, etc.) live inside the states. Invalid transitions throw InvalidTransitionException (mapped to HTTP 409); a wrong actor throws ForbiddenException (403). Status is stored in the DB as a string; ExchangeRequest entity holds a std::unique_ptr<IExchangeState> created by ExchangeStateFactory::fromString(). ExchangeRequestService must call entity.accept()/reject()/... and must NOT contain if/else or switch on status strings.
- STATE CONTEXT: the ctx passed to states is an ExchangeContext holding the request's sender/receiver ids and precomputed facts such as hasCompletedSession. The service fills it (using SessionRepository) before calling the state. States never access repositories.
- OBSERVER: ISubject (attach/detach/notify), IObserver (onEvent(const DomainEvent&)). NotificationManager implements ISubject and is injected into ExchangeRequestService, SessionService, and ReviewService. UserNotificationObserver implements IObserver. Events: RequestCreated, RequestAccepted, RequestRejected, RequestCancelled, RequestCompleted, SessionScheduled, SessionUpdated, SessionCancelled, ReviewReceived. A DomainEvent carries: type, actorId, recipientId (the other participant), relatedEntityId, and a small payload map for message text. Services only publish events; they never create or save notifications directly.
- FACTORY METHOD: abstract NotificationCreator with virtual std::unique_ptr<Notification> createNotification(const DomainEvent&) = 0. Every event type has exactly one creator:
  RequestCreated -> ExchangeRequestNotificationCreator -> ExchangeRequestNotification
  RequestAccepted -> RequestAcceptedNotificationCreator -> RequestAcceptedNotification
  RequestRejected -> RequestRejectedNotificationCreator -> RequestRejectedNotification
  RequestCancelled -> RequestCancelledNotificationCreator -> RequestCancelledNotification
  RequestCompleted -> RequestCompletedNotificationCreator -> RequestCompletedNotification
  SessionScheduled -> SessionScheduledNotificationCreator -> SessionScheduledNotification
  SessionUpdated -> SessionUpdatedNotificationCreator -> SessionUpdatedNotification
  SessionCancelled -> SessionCancelledNotificationCreator -> SessionCancelledNotification
  ReviewReceived -> ReviewReceivedNotificationCreator -> ReviewReceivedNotification
  A NotificationCreatorRegistry maps event type -> creator; adding a new notification type means adding a creator and registering it, with no changes to services. Startup fails fast (logged error) if any event type has no registered creator.
- TRANSACTIONS: a TransactionScope (unit of work) owned by the service opens the transaction. Repositories obtain the active database handle from a shared DbSessionProvider, which returns the open transaction when one exists and the normal connection otherwise. NotificationManager.notify() is called INSIDE the scope, so the notification is saved in the same transaction. Observers, creators, and states never know about transactions. If anything throws, the whole transaction rolls back.
- FLOW (must be demonstrable): ExchangeRequestService.accept() -> open TransactionScope -> build ExchangeContext -> entity.accept() state transition -> ExchangeRequestRepository.save() -> NotificationManager.notify(RequestAccepted) -> UserNotificationObserver.onEvent() -> NotificationCreatorRegistry picks RequestAcceptedNotificationCreator -> createNotification() -> NotificationRepository.save() -> commit.

8. BACKEND ARCHITECTURE
backend/src/ with: controllers/, services/, repositories/, models/, interfaces/, patterns/{strategy,state,observer,factory}/, middleware/, utils/, config/. Rules: controllers only parse/validate input and map results to HTTP; services hold business logic and never contain SQL; repositories own all SQL using parameterized queries only. Use constructor injection; wire everything in one composition root (main.cpp or AppContainer). Use Drogon's synchronous DB API inside services/repositories for simplicity. Follow SOLID, high cohesion, low coupling. Tests live in backend/tests/.

9. REST API
Auth: POST /api/auth/register, POST /api/auth/login.
Users: GET /api/users/me, PUT /api/users/me, POST /api/users/me/avatar (multipart; jpg/png/webp; max 2 MB; stored in backend/uploads/ with a generated file name, served statically), GET /api/users?search=&skillId=&categoryId=, GET /api/users/{id}, GET /api/users/{id}/reviews.
Skills: GET /api/skills?search=&categoryId=, GET /api/skill-categories, GET /api/users/me/skills, POST /api/users/me/offered-skills, POST /api/users/me/wanted-skills, DELETE /api/users/me/offered-skills/{skillId}, DELETE /api/users/me/wanted-skills/{skillId}.
Matching: GET /api/matches?strategy=, GET /api/matches/{userId}.
Exchange: POST /api/exchange-requests, GET /api/exchange-requests/incoming, GET /api/exchange-requests/outgoing, PATCH /api/exchange-requests/{id}/accept | /reject | /cancel | /complete.
Sessions: POST /api/sessions, GET /api/sessions?scope=upcoming|history, GET /api/sessions/{id}, PUT /api/sessions/{id}, PATCH /api/sessions/{id}/status.
Reviews: POST /api/reviews.
Notifications: GET /api/notifications, GET /api/notifications/unread-count, PATCH /api/notifications/{id}/read, PATCH /api/notifications/read-all.
Reports: POST /api/reports.
Admin: GET /api/admin/dashboard, GET /api/admin/users, PATCH /api/admin/users/{id}/status, GET /api/admin/exchange-requests, GET /api/admin/reports, PATCH /api/admin/reports/{id}, POST /api/admin/skills, PUT /api/admin/skills/{id}, DELETE /api/admin/skills/{id}, POST /api/admin/skill-categories.
List endpoints accept ?page=&pageSize= (default 1 and 20, max 100).
All errors use one JSON shape: { "error": { "code": "STRING_CODE", "message": "..." } }. Status codes: 400 validation, 401 unauthenticated, 403 forbidden, 404 not found, 409 conflict / invalid transition, 500 unexpected (no internal details leaked).

10. SECURITY
Argon2id hashing via libsodium; JWT (HS256, secret from env var SKILLBRIDGE_JWT_SECRET, 24h expiry) carrying only user id; the server refuses to start if the secret is missing; role and status always loaded from DB; parameterized queries everywhere; input validation in controllers; ownership checks on every protected resource; CORS limited to the frontend origin from config; centralized exception-to-HTTP mapping. Logout is client-side (token discarded).

11. FRONTEND
Pages: Landing, Register, Login, Dashboard, My Profile, Browse Users, User Details, Exchange Requests, Learning Sessions, Notifications, Admin Dashboard (users, skills, reports, statistics). Modern SaaS dashboard look: dark navy + white + one blue/purple accent, responsive, accessible forms, loading/empty/error states, subtle animations. Every page uses the real API; no hardcoded data. API base URL comes from VITE_API_URL.

12. TESTING
GoogleTest for: both matching strategies (including one-way and zero-wanted edge cases), every valid and invalid exchange state transition (including wrong-actor cases), notification creator selection and content for every event type, observer delivery, transaction rollback when notification saving fails, authorization rules in services (non-receiver cannot accept, non-participant cannot review, duplicate review rejected). Plus a Postman collection in docs/postman/.

13. DOCUMENTATION
README.md: overview, features, stack, architecture, folder structure, schema, pattern explanations with a real execution example each, setup, build, run, API reference, tests. Mermaid UML class diagram and ER diagram in docs/.