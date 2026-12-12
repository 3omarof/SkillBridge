# Frontend pages and API calls

The app uses the shared Axios client in `frontend/src/api/client.js`. Protected page loads also call `GET /api/users/me` during auth restoration. “Page” columns in list responses use `{ "items": [], "page": 1, "pageSize": 20, "total": 0 }` where pagination is supported. The current backend pagination envelope is implemented for public users, admin users, skills, and notifications.

| Page | Route | API endpoints called |
| --- | --- | --- |
| Landing | `/` | `GET /api/skills?page=1&pageSize=8`; `GET /api/skill-categories` |
| Register | `/register` | `POST /api/auth/register` |
| Login | `/login` | `POST /api/auth/login` |
| Dashboard | `/dashboard` | Auth restore: `GET /api/users/me`; `GET /api/matches`; `GET /api/exchange-requests/incoming`; `GET /api/exchange-requests/outgoing`; `GET /api/sessions?scope=upcoming`; `GET /api/sessions?scope=history`; navbar unread polling: `GET /api/notifications/unread-count` |
| My Profile | `/profile` | `GET /api/users/me`; `GET /api/users/me/skills`; `GET /api/skills`; `PUT /api/users/me`; `POST /api/users/me/avatar`; `POST /api/users/me/offered-skills`; `DELETE /api/users/me/offered-skills/{skillId}`; `POST /api/users/me/wanted-skills`; `DELETE /api/users/me/wanted-skills/{skillId}` |
| Browse Users | `/users` | `GET /api/users?search=&skillId=&categoryId=&page=&pageSize=`; `GET /api/matches?strategy=`; `GET /api/skill-categories`; `GET /api/skills?categoryId=&page=&pageSize=` |
| User Details | `/users/{userId}` | `GET /api/users/{userId}` (profile, ratings, `offeredSkills`, `wantedSkills`); `GET /api/matches/{userId}`; `GET /api/users/{userId}/reviews`; `POST /api/exchange-requests`; `POST /api/reports` |
| Exchange Requests | `/exchanges` | `GET /api/exchange-requests/incoming`; `GET /api/exchange-requests/outgoing`; `GET /api/users/{partnerId}/reviews`; `PATCH /api/exchange-requests/{id}/{accept\|reject\|cancel\|complete}`; `POST /api/reviews` |
| Learning Sessions | `/sessions` | `GET /api/sessions?scope=upcoming`; `GET /api/sessions?scope=history`; `GET /api/exchange-requests/incoming`; `GET /api/exchange-requests/outgoing`; `GET /api/users/me/skills`; `GET /api/matches/{partnerId}`; `GET /api/users/{partnerId}`; `POST /api/sessions`; `PATCH /api/sessions/{id}/status` |
| Notifications | `/notifications` | `GET /api/notifications?page=&pageSize=`; `PATCH /api/notifications/{id}/read`; `PATCH /api/notifications/read-all` |
| Admin Dashboard | `/admin` | `GET /api/admin/dashboard`; `GET /api/admin/users?page=&pageSize=`; `PATCH /api/admin/users/{id}/status`; `GET /api/skills?page=&pageSize=`; `GET /api/skill-categories`; `POST /api/admin/skills`; `PUT /api/admin/skills/{id}`; `DELETE /api/admin/skills/{id}`; `POST /api/admin/skill-categories`; `GET /api/admin/reports?status=`; `PATCH /api/admin/reports/{id}`; `GET /api/admin/exchange-requests?status=` |

## Response and action metadata

- API errors are read through `extractApiError`, which returns `{ code, message }` from the backend's `{ error: { code, message } }` response shape.
- Exchange requests expose `allowedActions`, computed by their State object for the signed-in actor. The page uses this list to decide which transition buttons to render.
- Learning sessions expose `allowedStatusTransitions`, computed from the backend session transition table and the authenticated participant id.
- Avatar paths returned by the backend are prefixed with `VITE_API_URL` before rendering.

## Playwright setup

Start the backend against a fresh seeded database, then from `frontend/` run:

```sh
npm ci
npx playwright install chromium
npm run test:e2e
```

The end-to-end walkthrough uses Ava Chen and Noah Hassan from `docs/SEED_DATA.md` and the documented local seed password. It also signs in as the seeded admin, suspends a user, checks browser console errors, and captures page screenshots at desktop and 375px widths into `docs/screenshots/`.
