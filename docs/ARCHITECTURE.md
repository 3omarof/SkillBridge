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
- The CMake configure, full build, GoogleTest run, and live curl demonstration were unavailable in this environment.
