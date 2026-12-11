# Phase 3 demonstration record

## Run context

The Phase 3 walkthrough ran on 2026-12-11 in WSL Ubuntu 22.04 against a fresh temporary SQLite database and the built Drogon server. The seeded pair was Ava Chen (user 2) and Noah Hassan (user 3); Mia Patel was the third user. Login JWTs and the temporary signing secret are omitted from this record.

The database used the documented development seed password, SkillBridge-Local-Seed-2026!, and a temporary local admin account. The demo server used port 8080 and was stopped after the run.

## Twelve-step curl walkthrough

Each entry records the curl request, HTTP status, and actual response body. Values in Authorization headers are represented by shell variables; the JWT values are intentionally omitted.

### 1a. Default mutual matches

Command: curl -i -H "$AUTH_A" "$BASE/api/matches"

    HTTP_STATUS: 200
    BODY:
    [{"canLearn":[{"category":"Design","id":6,"level":"Intermediate","name":"UI/UX"}],"canTeach":[{"category":"Programming","id":1,"level":"Advanced","name":"C++"}],"isMutual":true,"score":100,"user":{"bio":"Product designer interested in systems programming.","experience_level":"Advanced","full_name":"Noah Hassan","id":3,"location":"Alexandria","profile_picture_path":""}}]

### 1b. Weighted matches

Command: curl -i -H "$AUTH_A" "$BASE/api/matches?strategy=weighted"

    HTTP_STATUS: 200
    BODY:
    [{"canLearn":[{"category":"Design","id":6,"level":"Intermediate","name":"UI/UX"}],"canTeach":[{"category":"Programming","id":1,"level":"Advanced","name":"C++"}],"isMutual":true,"score":83,"user":{"bio":"Product designer interested in systems programming.","experience_level":"Advanced","full_name":"Noah Hassan","id":3,"location":"Alexandria","profile_picture_path":""}}]

### 2. Ava creates an exchange request

Command: curl -i -X POST -H "$AUTH_A" -H 'Content-Type: application/json' -d '{"receiverId":3,"message":"I can teach C++ in exchange for UI/UX."}' "$BASE/api/exchange-requests"

    HTTP_STATUS: 201
    BODY:
    {"id":1,"message":"I can teach C++ in exchange for UI/UX.","receiver_id":3,"sender_id":2,"status":"Pending"}

### 3a. Noah sees the notification

Command: curl -i -H "$AUTH_B" "$BASE/api/notifications"

    HTTP_STATUS: 200
    BODY:
    [{"created_at":"2026-12-11T08:49:54Z","id":1,"is_read":false,"message":"I can teach C++ in exchange for UI/UX.","related_entity_id":1,"title":"New exchange request","type":"RequestCreated"}]

### 3b. Noah unread count

Command: curl -i -H "$AUTH_B" "$BASE/api/notifications/unread-count"

    HTTP_STATUS: 200
    BODY:
    {"unreadCount":1}

### 4. Noah accepts

Command: curl -i -X PATCH -H "$AUTH_B" "$BASE/api/exchange-requests/1/accept"

    HTTP_STATUS: 200
    BODY:
    {"id":1,"message":"I can teach C++ in exchange for UI/UX.","receiver_id":3,"sender_id":2,"status":"Accepted"}

### 5. Ava sees the acceptance notification

Command: curl -i -H "$AUTH_A" "$BASE/api/notifications"

    HTTP_STATUS: 200
    BODY:
    [{"created_at":"2026-12-11T08:49:54Z","id":2,"is_read":false,"message":"Your skill exchange request was accepted.","related_entity_id":1,"title":"Exchange request accepted","type":"RequestAccepted"}]

### 6. Ava schedules a C++ session

Command: curl -i -X POST -H "$AUTH_A" -H 'Content-Type: application/json' -d '{"exchange_request_id":1,"skill_id":1,"teacher_id":2,"learner_id":3,"scheduled_at":"2099-01-01T12:00:00Z","duration_minutes":60,"details":"First lesson"}' "$BASE/api/sessions"

    HTTP_STATUS: 201
    BODY:
    {"details":"First lesson","duration_minutes":60,"exchange_request_id":1,"id":1,"learner_id":3,"scheduled_at":"2099-01-01T12:00:00Z","skill_id":1,"status":"Scheduled","teacher_id":2}

### 7a. Session Scheduled to InProgress

Command: curl -i -X PATCH -H "$AUTH_A" -H 'Content-Type: application/json' -d '{"status":"InProgress"}' "$BASE/api/sessions/1/status"

    HTTP_STATUS: 200
    BODY:
    {"details":"First lesson","duration_minutes":60,"exchange_request_id":1,"id":1,"learner_id":3,"scheduled_at":"2099-01-01T12:00:00Z","skill_id":1,"status":"InProgress","teacher_id":2}

### 7b. Session InProgress to Completed

Command: curl -i -X PATCH -H "$AUTH_B" -H 'Content-Type: application/json' -d '{"status":"Completed"}' "$BASE/api/sessions/1/status"

    HTTP_STATUS: 200
    BODY:
    {"details":"First lesson","duration_minutes":60,"exchange_request_id":1,"id":1,"learner_id":3,"scheduled_at":"2099-01-01T12:00:00Z","skill_id":1,"status":"Completed","teacher_id":2}

### 8. Ava completes the exchange

Command: curl -i -X PATCH -H "$AUTH_A" "$BASE/api/exchange-requests/1/complete"

    HTTP_STATUS: 200
    BODY:
    {"id":1,"message":"I can teach C++ in exchange for UI/UX.","receiver_id":3,"sender_id":2,"status":"Completed"}

### 9a. Ava reviews Noah

Command: curl -i -X POST -H "$AUTH_A" -H 'Content-Type: application/json' -d '{"exchange_request_id":1,"rating":5,"comment":"Great exchange."}' "$BASE/api/reviews"

    HTTP_STATUS: 201
    BODY:
    {"comment":"Great exchange.","created_at":"","exchange_request_id":1,"id":1,"rating":5,"reviewee_id":3,"reviewer_id":2}

### 9b. Noah reviews Ava

Command: curl -i -X POST -H "$AUTH_B" -H 'Content-Type: application/json' -d '{"exchange_request_id":1,"rating":5,"comment":"Excellent partner."}' "$BASE/api/reviews"

    HTTP_STATUS: 201
    BODY:
    {"comment":"Excellent partner.","created_at":"","exchange_request_id":1,"id":2,"rating":5,"reviewee_id":2,"reviewer_id":3}

### 9c. Noah profile rating

Command: curl -i -H "$AUTH_A" "$BASE/api/users/3"

    HTTP_STATUS: 200
    BODY:
    {"averageRating":5.0,"bio":"Product designer interested in systems programming.","experience_level":"Advanced","full_name":"Noah Hassan","id":3,"location":"Alexandria","profile_picture_path":"","reviewCount":1}

### 10. Duplicate review

Command: repeat step 9a

    HTTP_STATUS: 409
    BODY:
    {"error":{"code":"CONFLICT","message":"A review already exists for this exchange"}}

### 11a. Create and accept another request

Command 1: curl -i -X POST -H "$AUTH_A" -H 'Content-Type: application/json' -d '{"receiverId":3,"message":"Second exchange."}' "$BASE/api/exchange-requests"

    HTTP_STATUS: 201
    BODY:
    {"id":2,"message":"Second exchange.","receiver_id":3,"sender_id":2,"status":"Pending"}

Command 2: curl -i -X PATCH -H "$AUTH_B" "$BASE/api/exchange-requests/2/accept"

    HTTP_STATUS: 200
    BODY:
    {"id":2,"message":"Second exchange.","receiver_id":3,"sender_id":2,"status":"Accepted"}

### 11b. Accept the already accepted request again

Command: curl -i -X PATCH -H "$AUTH_B" "$BASE/api/exchange-requests/2/accept"

    HTTP_STATUS: 409
    BODY:
    {"error":{"code":"INVALID_TRANSITION","message":"Cannot accept an exchange request in Accepted state"}}

### 12. Third user attempts a nonparticipant action

Command: curl -i -X PATCH -H "$AUTH_C" "$BASE/api/exchange-requests/2/accept"

    HTTP_STATUS: 404
    BODY:
    {"error":{"code":"NOT_FOUND","message":"Exchange request not found"}}

## Observed acceptance FLOW log

These are the actual DEBUG lines from the acceptance request in step 4:

    20261211 08:49:54.744909 UTC 463 DEBUG [transition] Exchange state transition id=1 actor=3 state=Accepted - ExchangeRequestService.cpp:25
    20261211 08:49:54.745026 UTC 463 DEBUG [save] Exchange request repository saved id=1 status=Accepted - ExchangeRequestRepository.cpp:13
    20261211 08:49:54.745031 UTC 463 DEBUG [notify] Observer notify event=RequestAccepted actor=3 recipient=2 - NotificationManager.cpp:7
    20261211 08:49:54.745033 UTC 463 DEBUG [onEvent] Observer received event=RequestAccepted recipient=2 - UserNotificationObserver.cpp:6
    20261211 08:49:54.745039 UTC 463 DEBUG [create] Factory selected creator for event=RequestAccepted - NotificationCreatorRegistry.cpp:8
    20261211 08:49:54.745047 UTC 463 DEBUG [save] Repository saving notification userId=2 type=RequestAccepted - NotificationRepository.cpp:9
    20261211 08:49:54.745097 UTC 463 DEBUG [save] Repository saved notification id=2 - NotificationRepository.cpp:9
    20261211 08:49:54.745098 UTC 463 DEBUG [onEvent] Notification saved event=RequestAccepted notificationId=2 - UserNotificationObserver.cpp:6
    20261211 08:49:54.745100 UTC 463 DEBUG [transition] Exchange transaction committing id=1 - ExchangeRequestService.cpp:25
    20261211 08:49:54.749416 UTC 463 DEBUG [transition] Exchange transaction committed id=1 - ExchangeRequestService.cpp:25

## Required status-string grep

Command: rg -n '"(Pending|Accepted|Rejected|Cancelled|Completed)"' backend/src/services/

    Output: no matches
    Exit code: 1 (ripgrep uses 1 to indicate no matches)

## Build and CTest

Build command: cmake --build backend/build -j2

    Result: skillbridge_core, skillbridge_server, and skillbridge_tests built successfully with zero errors.

CTest command: ctest --test-dir backend/build --output-on-failure

    23/23 tests passed.
    100% tests passed, 0 tests failed out of 23
    Total Test time (real) = 1.24 sec

The suite covered Argon2id hashing, JWTs, error mapping, notification creators and Observer delivery, exchange states and rollback, session transitions/authorization, reviews, matching scores, and match filtering/sorting.
