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
- Drogon API signatures and CMake targets must be confirmed by building against v1.9.11 on Ubuntu 22.04. This Windows host has no CMake, WSL, Drogon, or libsodium development headers.
- Dashboard statistics, reports, exchange/review endpoints, and other later-phase workflows are intentionally out of scope.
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
- The host did not provide CMake, CTest, Drogon headers, or a running configured service. Therefore the full backend build, GoogleTest suite, curl walkthrough, and observed FLOW log capture remain unverified. See `docs/demo/phase3.md`.
- Integration coverage still needs to exercise failing notification persistence rollback with a temporary SQLite database and verify session creation authorization against a running service.
- The architecture diagram remains incomplete from the absent Phase 1 artifact; this phase adds the requested pattern map but does not recreate the original UML and ER diagrams.
- The CMake configure, full build, GoogleTest run, and live curl demonstration were unavailable in this environment.
