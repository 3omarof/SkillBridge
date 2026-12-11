#pragma once
#include <cstdint>
namespace skillbridge {
struct ExchangeContext {
 std::int64_t senderId{};
 std::int64_t receiverId{};
 bool hasCompletedSession{false};
 bool hasOpenSessions{false};
};
}
