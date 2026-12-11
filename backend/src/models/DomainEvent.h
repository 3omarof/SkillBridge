#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
namespace skillbridge {
struct DomainEvent {
 std::string type;
 std::int64_t actorId{};
 std::int64_t recipientId{};
 std::int64_t relatedEntityId{};
 std::unordered_map<std::string,std::string> payload;
};
namespace EventType {
inline const std::string RequestCreated="RequestCreated";
inline const std::string RequestAccepted="RequestAccepted";
inline const std::string RequestRejected="RequestRejected";
inline const std::string RequestCancelled="RequestCancelled";
inline const std::string RequestCompleted="RequestCompleted";
inline const std::string SessionScheduled="SessionScheduled";
inline const std::string SessionUpdated="SessionUpdated";
inline const std::string SessionCancelled="SessionCancelled";
inline const std::string ReviewReceived="ReviewReceived";
}
}
