# SkillBridge

SkillBridge is a mutual skill exchange platform. Phases 2 and 3 provide a C++17/Drogon backend with SQLite, libsodium Argon2id, and jwt-cpp, covering authentication, profiles, skill catalogs, matching, exchange requests, sessions, notifications, reviews, and admin reporting.

## Prerequisites

Target build environment is Ubuntu 22.04+ or WSL2 on Windows. Install SQLite development headers before building Drogon so SQLite support is enabled.

```sh
sudo apt update
sudo apt install -y build-essential cmake git pkg-config libsqlite3-dev libsodium-dev libjsoncpp-dev uuid-dev zlib1g-dev libssl-dev libbrotli-dev libhiredis-dev
git clone --depth 1 --branch v1.9.11 https://github.com/drogonframework/drogon.git /tmp/drogon
cmake -S /tmp/drogon -B /tmp/drogon/build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
cmake --build /tmp/drogon/build -j2
sudo cmake --install /tmp/drogon/build
sudo ldconfig
```

CMake fetches jwt-cpp v0.7.1 and GoogleTest v1.15.2.

## Build

```sh
cmake -S backend -B backend/build
cmake --build backend/build -j2
ctest --test-dir backend/build --output-on-failure
```

## Environment

Copy `backend/.env.example` and export values in your shell; the server does not load dotenv files.

- `SKILLBRIDGE_JWT_SECRET`: required; the server exits if missing. Use a strong random secret.
- `SKILLBRIDGE_ADMIN_EMAIL` and `SKILLBRIDGE_ADMIN_PASSWORD`: optional; create the initial admin if no admin exists.
- `SKILLBRIDGE_SEED_PASSWORD`: optional local fixture password. When unset, development fixtures use `SkillBridge-Local-Seed-2026!`. This fallback is development-only; set an explicit value outside local demos.

## Run and reset

Run from the repository root so the config, schema, and seed paths resolve:

```sh
export SKILLBRIDGE_JWT_SECRET="$(openssl rand -hex 32)"
export SKILLBRIDGE_ADMIN_EMAIL="admin@example.test"
export SKILLBRIDGE_ADMIN_PASSWORD="change-this-admin-password"
./backend/build/skillbridge_server
```

The server listens on the port in `backend/config.json` (8080 by default), applies the versioned schema migration, and seeds the catalog. Sample accounts are created only when the users table is initially empty and `seed_sample_data` is true. To reset the local database, stop the server and run `rm -f backend/data/skillbridge.db`, then start it again.

## Available API slice

- `POST /api/auth/register` with `full_name,email,password`
- `POST /api/auth/login` with `email,password`
- `GET /api/users/me` and `PUT /api/users/me` with a bearer token
- `POST /api/users/me/avatar` for signature-checked JPG, PNG, or WebP
- `GET /api/users?search=&skillId=&categoryId=&page=&pageSize=` and `GET /api/users/{id}`
- `GET /api/skills?search=&categoryId=&page=&pageSize=` and `GET /api/skill-categories`
- `GET /api/users/me/skills`
- `POST /api/users/me/offered-skills` and `POST /api/users/me/wanted-skills`
- `DELETE /api/users/me/offered-skills/{skillId}` and `DELETE /api/users/me/wanted-skills/{skillId}`
- `GET /api/admin/users` and `PATCH /api/admin/users/{id}/status`
- Admin skill/category creation and skill update/delete endpoints

CORS allows only the origin configured in `backend/config.json`; avatar static paths are served under `/uploads/`.

## Frontend setup

Use Node.js 22 or newer with npm. From `frontend/`, install the exact lockfile dependencies and copy the environment template:

```sh
cd frontend
npm ci
cp .env.example .env
npm run dev
```

`VITE_API_URL` defaults to `http://localhost:8080`. The Vite development server binds to port 5173, matching the backend CORS origin. `npm run build` creates the production bundle in `frontend/dist/`; `npm run lint` checks the JavaScript and JSX. For browser tests, install Chromium once with `npx playwright install chromium`, start the backend against a fresh seeded database, then run `npm run test:e2e`.

See [frontend routes and API calls](docs/FRONTEND.md) for the page-by-page endpoint list.

## Phase 2/3 verification

Built with CMake 3.22.1 on Ubuntu 22.04 WSL and system Drogon 1.9.14. `cmake --build backend/build -j2` completed successfully and CTest passed **25/25** tests. The Phase 2-specific test selection passed **5/5**. Live acceptance walkthroughs are in [Phase 2 demo](docs/demo/phase2.md) and [Phase 3 demo](docs/demo/phase3.md). The required Drogon 1.9.11 source build remains a release-time compatibility check.
