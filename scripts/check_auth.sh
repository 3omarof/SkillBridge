#!/usr/bin/env bash
set -euo pipefail

BASE_URL="${BASE_URL:-http://localhost:8080}"
SEED_PASSWORD="${SKILLBRIDGE_SEED_PASSWORD:-SkillBridge-Local-Seed-2026!}"

LOGIN_JSON=$(curl -sS -X POST "$BASE_URL/api/auth/login" \
  -H "Content-Type: application/json" \
  -d "{\"email\":\"ava@example.test\",\"password\":\"$SEED_PASSWORD\"}")
USER_TOKEN=$(printf '%s' "$LOGIN_JSON" | sed -n 's/.*"token":"\([^"]*\)".*/\1/p')

if [ -z "$USER_TOKEN" ]; then
  echo "Failed to log in as seeded user ava@example.test"
  echo "$LOGIN_JSON"
  exit 1
fi

failures=0

check() {
  local label="$1"
  local method="$2"
  local path="$3"
  local token="$4"
  local expected="$5"
  local body="${6:-}"

  local args=(-sS -o /dev/null -w "%{http_code}" -X "$method" "$BASE_URL$path")
  if [ -n "$token" ]; then
    args+=(-H "Authorization: Bearer $token")
  fi
  if [ -n "$body" ]; then
    args+=(-H "Content-Type: application/json" -d "$body")
  fi

  local status
  status=$(curl "${args[@]}")
  printf "%-48s -> %s (expected %s)\n" "$label" "$status" "$expected"
  if [ "$status" != "$expected" ]; then
    failures=$((failures + 1))
  fi
}

echo "=== Public catalog (no token -> 200) ==="
check "GET /api/skills" GET "/api/skills" "" "200"
check "GET /api/skill-categories" GET "/api/skill-categories" "" "200"

echo ""
echo "=== Protected endpoints without token (expected 401) ==="
check "GET /api/users/me" GET "/api/users/me" "" "401"
check "PUT /api/users/me" PUT "/api/users/me" "" "401" "{}"
check "POST /api/users/me/avatar" POST "/api/users/me/avatar" "" "401"
check "GET /api/users" GET "/api/users" "" "401"
check "GET /api/users/3" GET "/api/users/3" "" "401"
check "GET /api/users/3/reviews" GET "/api/users/3/reviews" "" "401"
check "GET /api/users/me/skills" GET "/api/users/me/skills" "" "401"
check "POST /api/users/me/offered-skills" POST "/api/users/me/offered-skills" "" "401" "{}"
check "DELETE /api/users/me/offered-skills/1" DELETE "/api/users/me/offered-skills/1" "" "401"
check "POST /api/users/me/wanted-skills" POST "/api/users/me/wanted-skills" "" "401" "{}"
check "DELETE /api/users/me/wanted-skills/1" DELETE "/api/users/me/wanted-skills/1" "" "401"
check "GET /api/matches" GET "/api/matches" "" "401"
check "GET /api/matches/3" GET "/api/matches/3" "" "401"
check "POST /api/exchange-requests" POST "/api/exchange-requests" "" "401" "{}"
check "GET /api/exchange-requests/incoming" GET "/api/exchange-requests/incoming" "" "401"
check "GET /api/exchange-requests/outgoing" GET "/api/exchange-requests/outgoing" "" "401"
check "PATCH /api/exchange-requests/1/accept" PATCH "/api/exchange-requests/1/accept" "" "401"
check "PATCH /api/exchange-requests/1/reject" PATCH "/api/exchange-requests/1/reject" "" "401"
check "PATCH /api/exchange-requests/1/cancel" PATCH "/api/exchange-requests/1/cancel" "" "401"
check "PATCH /api/exchange-requests/1/complete" PATCH "/api/exchange-requests/1/complete" "" "401"
check "POST /api/sessions" POST "/api/sessions" "" "401" "{}"
check "GET /api/sessions?scope=upcoming" GET "/api/sessions?scope=upcoming" "" "401"
check "GET /api/sessions/1" GET "/api/sessions/1" "" "401"
check "PUT /api/sessions/1" PUT "/api/sessions/1" "" "401" "{}"
check "PATCH /api/sessions/1/status" PATCH "/api/sessions/1/status" "" "401" "{}"
check "POST /api/reviews" POST "/api/reviews" "" "401" "{}"
check "GET /api/notifications" GET "/api/notifications" "" "401"
check "GET /api/notifications/unread-count" GET "/api/notifications/unread-count" "" "401"
check "PATCH /api/notifications/1/read" PATCH "/api/notifications/1/read" "" "401"
check "PATCH /api/notifications/read-all" PATCH "/api/notifications/read-all" "" "401"
check "POST /api/reports" POST "/api/reports" "" "401" "{}"

echo ""
echo "=== Admin endpoints without token (expected 401) ==="
check "GET /api/admin/dashboard (no token)" GET "/api/admin/dashboard" "" "401"
check "GET /api/admin/users (no token)" GET "/api/admin/users" "" "401"
check "PATCH /api/admin/users/3/status (no token)" PATCH "/api/admin/users/3/status" "" "401" "{}"
check "GET /api/admin/exchange-requests (no token)" GET "/api/admin/exchange-requests" "" "401"
check "GET /api/admin/reports (no token)" GET "/api/admin/reports" "" "401"
check "PATCH /api/admin/reports/1 (no token)" PATCH "/api/admin/reports/1" "" "401" "{}"
check "POST /api/admin/skills (no token)" POST "/api/admin/skills" "" "401" "{}"
check "PUT /api/admin/skills/1 (no token)" PUT "/api/admin/skills/1" "" "401" "{}"
check "DELETE /api/admin/skills/1 (no token)" DELETE "/api/admin/skills/1" "" "401"
check "POST /api/admin/skill-categories (no token)" POST "/api/admin/skill-categories" "" "401" "{}"

echo ""
echo "=== Admin endpoints with normal user token (expected 403) ==="
check "GET /api/admin/dashboard (user)" GET "/api/admin/dashboard" "$USER_TOKEN" "403"
check "GET /api/admin/users (user)" GET "/api/admin/users" "$USER_TOKEN" "403"
check "PATCH /api/admin/users/3/status (user)" PATCH "/api/admin/users/3/status" "$USER_TOKEN" "403" "{\"status\":\"suspended\"}"
check "GET /api/admin/exchange-requests (user)" GET "/api/admin/exchange-requests" "$USER_TOKEN" "403"
check "GET /api/admin/reports (user)" GET "/api/admin/reports" "$USER_TOKEN" "403"
check "PATCH /api/admin/reports/1 (user)" PATCH "/api/admin/reports/1" "$USER_TOKEN" "403" "{\"status\":\"Resolved\"}"
check "POST /api/admin/skills (user)" POST "/api/admin/skills" "$USER_TOKEN" "403" "{\"name\":\"Go\",\"categoryId\":1}"
check "PUT /api/admin/skills/1 (user)" PUT "/api/admin/skills/1" "$USER_TOKEN" "403" "{\"name\":\"C++\",\"categoryId\":1}"
check "DELETE /api/admin/skills/1 (user)" DELETE "/api/admin/skills/1" "$USER_TOKEN" "403"
check "POST /api/admin/skill-categories (user)" POST "/api/admin/skill-categories" "$USER_TOKEN" "403" "{\"name\":\"Cloud\"}"

echo ""
if [ "$failures" -ne 0 ]; then
  echo "FAILED: $failures check(s) did not match expected status"
  exit 1
fi
echo "ALL AUTH CHECKS PASSED"
