# SkillBridge Architecture Baseline

This file restores the architecture baseline required by Phase 2. The original Phase 1 attachment remains the source of truth; `docs/PROJECT_SPEC.md` was extracted verbatim from its specification section.

## Planned backend layout

```text
backend/
  CMakeLists.txt
  config.json
  .env.example
  db/
    schema.sql
    seed.sql
    sample_users.json
  src/
    main.cpp
    config/ AppConfig.h/.cpp
    db/ DbSessionProvider.h/.cpp, TransactionScope.h/.cpp, MigrationRunner.h/.cpp
    models/ User, Skill, SkillCategory, UserOfferedSkill, UserWantedSkill
    repositories/ repositories for users, skills, categories and user skill associations
    services/ AuthService, UserService, SkillService, AdminService, Seeder
    controllers/ AuthController, UserController, SkillController, AdminController
    middleware/ AuthFilter, AdminFilter
    utils/ PasswordHasher, JwtService, ErrorMapper, exceptions
  tests/
frontend/
docs/
```

The Phase 2 code currently keeps route registration in the composition root; future controller extraction should retain constructor injection and keep SQL inside repositories.

## Decisions carried from the specification

- C++17 and Drogon serve REST/JSON. React/Vite is presentation only; all business rules remain in C++.
- SQLite3 is accessed only through repositories. One connection is opened, and foreign-key enforcement is enabled on it. The recursive connection mutex is held by a transaction scope for the duration of the transaction.
- Drogon is built from source at v1.9.11 after installing SQLite development headers. jwt-cpp v0.7.1 and GoogleTest v1.15.2 are fetched by CMake. SQLite3 and libsodium are system libraries.
- Passwords use libsodium Argon2id. JWTs use HS256, expire after 24 hours, and carry the user id as the subject.
- Services own business rules and transaction boundaries; repositories own parameterized SQL; controllers parse input and map results to HTTP.
- Static uploads are served from the configured backend uploads directory under /uploads/.

## Phase 2 implementation decisions and deviations

- The required Phase 1 docs were absent when Phase 2 started. PROJECT_SPEC.md was restored from the original attachment. This architecture file was reconstructed from that attachment and the Phase 2 brief.
- Schema migration version 1 applies schema.sql transactionally and sets PRAGMA user_version=1.
- The Phase 2 brief says the whole seed runs only when users are empty, while the source specification requires admin bootstrap whenever no admin exists. Admin seeding therefore runs whenever there is no admin; sample users are seeded only if the users table was empty at startup. The catalog seed is idempotent and runs at every startup.
- The development sample password fallback is SkillBridge-Local-Seed-2026! and is used only by the local fixture seeder.
- The first backend slice currently registers routes in main.cpp rather than separate controller classes. This keeps wiring centralized but falls short of the planned controller folder separation.

## Open Questions & Risks

- The architecture artifact was missing in the workspace. This baseline is less detailed than the requested Phase 1 architecture and does not reproduce its UML and ER diagrams.
- The completed build used Ubuntu 22.04 WSL with system Drogon 1.9.14, rather than the specification's Drogon 1.9.11 source build. Revalidate with 1.9.11 before release.
- Dashboard statistics and reports have implementation coverage; their live admin acceptance flows have not yet been captured in the curl walkthrough.
- Sample user emails/profile details are development fixtures only.
- Avatar validation must inspect file signatures and handle cleanup errors safely.

## Phase 3 Design Patterns Map

| Pattern | Files and classes | Workflow endpoint | Test coverage |
| --- | --- | --- | --- |
| Strategy | `backend/src/patterns/strategy/IMatchingStrategy.h`, `MatchingStrategies.h/.cpp`, `StrategyRegistry.h/.cpp`; `backend/src/models/MatchResult.h`; `backend/src/services/MatchingService.h/.cpp` | `GET /api/matches?strategy=mutual` or `weighted` | `backend/tests/matching_strategy_test.cpp` |
| State | `backend/src/patterns/state/IExchangeState.h`, `ExchangeStates.h/.cpp`, `ExchangeStateFactory.h/.cpp`; `backend/src/models/ExchangeContext.h`, `ExchangeRequest.h/.cpp`; `backend/src/services/ExchangeRequestService.h/.cpp` | `PATCH /api/exchange-requests/{id}/accept` (also reject, cancel, complete) | `backend/tests/exchange_state_test.cpp` |
| Observer | `backend/src/models/DomainEvent.h`; `backend/src/patterns/observer/ISubject.h`, `IObserver.h`, `NotificationManager.h/.cpp`, `UserNotificationObserver.h/.cpp` | `PATCH /api/exchange-requests/{id}/accept`; also session and review events | `backend/tests/notification_patterns_test.cpp` |
| Factory Method | `backend/src/models/Notification.h`; `backend/src/patterns/factory/NotificationCreator.h`, `NotificationCreators.h/.cpp`, `NotificationCreatorRegistry.h/.cpp`; `backend/src/repositories/NotificationRepository.h/.cpp` | `PATCH /api/exchange-requests/{id}/accept` creates a `RequestAcceptedNotification` | `backend/tests/notification_patterns_test.cpp` |

The exchange workflow opens `TransactionScope`, delegates the transition to the request state, saves the new status, publishes a `DomainEvent`, synchronously invokes the notification observer and factory, saves the notification on the same SQLite connection, then commits. A notification persistence exception unwinds the scope and rolls back the status update.

## Phase 3 Decisions and Open Questions

- Session transitions use a single transition table in `backend/src/models/SessionStatus.h`; cancellation cascades through `SessionRepository` inside the exchange request transaction.
- Phase 3 workflow controllers were added under `backend/src/controllers/`; the pre-existing Phase 2 routes remain in the composition root.
- Ubuntu 22.04 WSL provided CMake 3.22.1, CTest, Drogon 1.9.14, SQLite, and libsodium. The full build, all 23 CTest cases, and Phase 2/3 curl walkthroughs are recorded in `docs/demo/`.
- Integration coverage still needs to exercise failing notification persistence rollback with a temporary SQLite database and verify session creation authorization against a running service.
- The architecture diagram remains incomplete from the absent Phase 1 artifact; this phase adds the requested pattern map but does not recreate the original UML and ER diagrams.
- CMake disables jwt-cpp examples to avoid a duplicate JsonCpp target and provides an imported SQLite target fallback for distro packages that only export legacy variables.
- Integration coverage exercises notification persistence rollback and session creation authorization; the live walkthrough covers the core matching, exchange, session, notification, and review flows. Admin reports/dashboard and cancellation cascade still need live walkthrough coverage.

## Phase 4 Frontend Decisions

- The browser stores the bearer token in `localStorage` to meet the refresh/session persistence requirement. This is convenient but JavaScript executing through an XSS flaw could read the token; use a same-site HttpOnly cookie in a future security hardening pass.
- The frontend uses one Axios instance and one module per API resource. The shared response interceptor clears local session state on HTTP 401 and on `ACCOUNT_SUSPENDED` 403 responses.
- The installed public catalog endpoints (`GET /api/skills`, `GET /api/skill-categories`) are already unauthenticated. Paginated user, admin-user, skill, and notification endpoints now return consistent totals for accurate page counts.
- `frontend/` uses Vite 8, React 19, Tailwind 4's official Vite plugin, React Router 7, and Axios. Exact versions and the npm lockfile are committed.
- Added `allowedActions` to exchange response entities from the concrete State objects and `allowedStatusTransitions` to session responses from the shared transition table, limited to participants. The State test suites verify the advertised actions and transition metadata.
- Paginated user, admin-user, skill, and notification endpoints return `{items,page,pageSize,total}`. Count queries retain the same filters as their corresponding page queries; repository-level tests verify public-user and skill totals.
- No public-catalog backend change was needed: the existing `/api/skills` and `/api/skill-categories` routes were already public.
- The frontend source tree follows `pages/`, `components/`, `api/`, `context/`, and `hooks/`. Endpoint mapping is recorded in `docs/FRONTEND.md`.
- The modal traps keyboard focus, closes with Escape, and exposes dialog labels; authenticated layouts include a skip link, visible focus rings, and a mobile navigation menu with expanded state. Reduced-motion preferences disable the small CSS transitions and spinner animation.
- Notification unread counts poll every 30 seconds and refresh on domain actions that emit notification events, plus explicit read actions.
- Removed duplicate `GET /api/users/me` route handler in `backend/src/main.cpp` so profile responses consistently include `averageRating` and `reviewCount`.
- Extended `GET /api/users/{id}` in `backend/src/main.cpp` to return `offeredSkills` and `wantedSkills` via `SkillService::userSkills()`, enabling the User Details skills view and providing a fallback for session creation when a pair's match score is zero (`404` from `GET /api/matches/{userId}`).
- Open questions for Phase 5:
  - `PUT /api/sessions/{id}` is wired in `frontend/src/api/sessions.js`, though editing an existing `Scheduled` session's time/details does not yet have a dedicated UI modal.
  - Admin report dismissal uses `ConfirmDialog` directly; adding an optional note field inside the dismiss confirmation could be considered if moderators need custom dismissal notes in the UI.
  - Playwright E2E coverage exercises the core flow, screenshots, and admin user suspension; dedicated automated UI specs for avatar upload, report resolution, and expired/suspended token redirects can be added in Phase 5.
