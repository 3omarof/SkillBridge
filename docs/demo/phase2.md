# Phase 2 backend acceptance walkthrough

This walkthrough was run against an isolated SQLite database on the C++ backend built in WSL Ubuntu 22.04. The service was restarted against the same database to check persistence and seeding behavior. Tokens are redacted.

## Requests and observed responses

1. Register `demo.user@example.test` with `POST /api/auth/register` (`full_name`, `email`, `password`). **200**; created user id 12 and returned an access token (redacted).
2. Log in with `POST /api/auth/login`. **200**; returned an access token (redacted).
3. Call `GET /api/users/me` with the bearer token. **200**:

   ```json
   {"averageRating":null,"bio":"","email":"demo.user@example.test","experience_level":"Beginner","full_name":"Demo User","id":12,"location":"","profile_picture_path":"","reviewCount":0,"role":"user"}
   ```

4. Add offered C++ (skill id 1, Intermediate) using `POST /api/users/me/offered-skills`. **201**.
5. Repeat the same add. **409**: `{"error":{"code":"SKILL_ALREADY_ADDED","message":"Skill already added"}}`.
6. Call `GET /api/users/me` without authorization. **401**: `{"error":{"code":"INVALID_TOKEN","message":"Bearer token required"}}`.
7. Suspend user 12 using the seeded admin's `PATCH /api/admin/users/12/status`. **200**: `{"status":"updated"}`.
8. Log in as the suspended user. **403**: `{"error":{"code":"ACCOUNT_SUSPENDED","message":"Account is suspended"}}`.
9. Use the previously issued token for `GET /api/users/me`. **403** with the same `ACCOUNT_SUSPENDED` response, confirming suspension is checked on authenticated requests as well.

## Seed persistence

On a fresh database, seed counts were `users=11`, `skills=40`, `skill_categories=8`, `user_offered_skills=10`, `user_wanted_skills=9`. After registration and adding one offered skill, counts were `users=12`, `skills=40`, `skill_categories=8`, `user_offered_skills=11`, `user_wanted_skills=9`. Restarting the server against the same database preserved those counts exactly; `GET /api/skill-categories` returned **200** and 8 categories.

## Test verification

The Phase 2-specific CTest selection (`PasswordHasher|JwtService|ErrorMapper`) passed **5/5** tests. The full suite result is recorded in the project README and build verification.
