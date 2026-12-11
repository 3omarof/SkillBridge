# Phase 3 demonstration record

## Execution status

The live walkthrough and test suite were not run in this environment. `cmake` and `ctest` are not installed, and no Phase 3 server binary is available. No HTTP bodies or server logs are fabricated below. The commands and expected status codes are recorded so the run can be completed on the Ubuntu/Drogon setup described in the project docs.

Build and test result: **NOT RUN** (`cmake`/`ctest` command not found).

Required grep:

```text
Command: rg -n '"(Pending|Accepted|Rejected|Cancelled|Completed)"' backend/src/services/
Output: (empty)
Result: no status-string matches
```

## Setup commands

```bash
cmake -S backend -B backend/build -DSKILLBRIDGE_BUILD_TESTS=ON
cmake --build backend/build
ctest --test-dir backend/build --output-on-failure
SKILLBRIDGE_JWT_SECRET='replace-with-a-long-random-secret' backend/build/skillbridge_server
```

Open a second terminal after the server starts. Obtain tokens through the seeded user login route. Ava Chen and Noah Hassan are the mutual pair listed in `docs/SEED_DATA.md`.

```bash
BASE=http://localhost:8080
TOKEN_A='paste-ava-token-here'
TOKEN_B='paste-noah-token-here'
TOKEN_C='paste-third-user-token-here'
AUTH_A="Authorization: Bearer $TOKEN_A"
AUTH_B="Authorization: Bearer $TOKEN_B"
AUTH_C="Authorization: Bearer $TOKEN_C"
```

## Twelve-step curl walkthrough

Each command is ready to run after replacing the token and ID placeholders. Expected statuses are based on the API contract; actual status/body output is **not captured**.

| Step | Command | Expected HTTP status | Actual status + body |
| --- | --- | --- | --- |
| 1a | `curl -i -H "$AUTH_A" "$BASE/api/matches"` | 200; Noah appears with `isMutual: true` | Not run |
| 1b | `curl -i -H "$AUTH_A" "$BASE/api/matches?strategy=weighted"` | 200; Noah score differs from mutual | Not run |
| 2 | `curl -i -X POST -H "$AUTH_A" -H 'Content-Type: application/json' -d '{"receiverId":NOAH_ID,"message":"I can teach C++ in exchange for UI/UX."}' "$BASE/api/exchange-requests"` | 201 | Not run |
| 3a | `curl -i -H "$AUTH_B" "$BASE/api/notifications"` | 200; contains `RequestCreated` | Not run |
| 3b | `curl -i -H "$AUTH_B" "$BASE/api/notifications/unread-count"` | 200; unread count 1 | Not run |
| 4 | `curl -i -X PATCH -H "$AUTH_B" "$BASE/api/exchange-requests/REQUEST_ID/accept"` | 200 | Not run |
| 5 | `curl -i -H "$AUTH_A" "$BASE/api/notifications"` | 200; contains `RequestAccepted` | Not run |
| 6 | `curl -i -X POST -H "$AUTH_A" -H 'Content-Type: application/json' -d '{"exchange_request_id":REQUEST_ID,"skill_id":CPP_SKILL_ID,"teacher_id":AVA_ID,"learner_id":NOAH_ID,"scheduled_at":"FUTURE_UTC_ISO8601","duration_minutes":60,"details":"First lesson"}' "$BASE/api/sessions"` | 201 | Not run |
| 7a | `curl -i -X PATCH -H "$AUTH_A" -H 'Content-Type: application/json' -d '{"status":"InProgress"}' "$BASE/api/sessions/SESSION_ID/status"` | 200 | Not run |
| 7b | `curl -i -X PATCH -H "$AUTH_B" -H 'Content-Type: application/json' -d '{"status":"Completed"}' "$BASE/api/sessions/SESSION_ID/status"` | 200 | Not run |
| 8 | `curl -i -X PATCH -H "$AUTH_A" "$BASE/api/exchange-requests/REQUEST_ID/complete"` | 200 | Not run |
| 9a | `curl -i -X POST -H "$AUTH_A" -H 'Content-Type: application/json' -d '{"exchange_request_id":REQUEST_ID,"rating":5,"comment":"Great exchange."}' "$BASE/api/reviews"` | 201 | Not run |
| 9b | `curl -i -X POST -H "$AUTH_B" -H 'Content-Type: application/json' -d '{"exchange_request_id":REQUEST_ID,"rating":5,"comment":"Excellent partner."}' "$BASE/api/reviews"` | 201 | Not run |
| 9c | `curl -i -H "$AUTH_A" "$BASE/api/users/NOAH_ID"` | 200; includes `averageRating` and `reviewCount` | Not run |
| 10 | Repeat step 9a | 409 | Not run |
| 11a | Create a second exchange request, accept it once | 201 then 200 | Not run |
| 11b | Accept that same request again | 409 | Not run |
| 12 | `curl -i -X PATCH -H "$AUTH_C" "$BASE/api/exchange-requests/REQUEST_ID/accept"` | 404 for a non-participant | Not run |

## FLOW logs

The actual server log excerpt is **not captured** because the server could not be built or started here. On a successful acceptance run, the expected DEBUG messages should appear in this order (message text shown as a checklist, not observed output):

1. `Exchange state transition ...`
2. `Exchange request repository saved ...`
3. `Observer notify event=RequestAccepted ...`
4. `Observer received event=RequestAccepted ...`
5. `Factory selected creator for event=RequestAccepted`
6. `Repository saving notification ...`
7. `Repository saved notification ...`
8. `Notification saved event=RequestAccepted ...`
9. `Exchange transaction committed ...`

## Test summary

```text
Test project: backend/build
Tests run: NOT RUN
Passed: NOT AVAILABLE
Failed: NOT AVAILABLE
Reason: ctest is not installed in the current environment.
```
