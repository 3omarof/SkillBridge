#pragma once
#include <cstdint>
#include <optional>
#include <string>
namespace skillbridge {
struct Notification {
 virtual ~Notification()=default;
 std::int64_t id{};
 std::int64_t userId{};
 std::string type,title,message;
 std::optional<std::int64_t> relatedEntityId;
 bool isRead{false};
 std::string createdAt;
};
#define SKILLBRIDGE_NOTIFICATION_TYPE(Name) struct Name final:Notification{ Name(){ type=#Name; } };
SKILLBRIDGE_NOTIFICATION_TYPE(ExchangeRequestNotification)
SKILLBRIDGE_NOTIFICATION_TYPE(RequestAcceptedNotification)
SKILLBRIDGE_NOTIFICATION_TYPE(RequestRejectedNotification)
SKILLBRIDGE_NOTIFICATION_TYPE(RequestCancelledNotification)
SKILLBRIDGE_NOTIFICATION_TYPE(RequestCompletedNotification)
SKILLBRIDGE_NOTIFICATION_TYPE(SessionScheduledNotification)
SKILLBRIDGE_NOTIFICATION_TYPE(SessionUpdatedNotification)
SKILLBRIDGE_NOTIFICATION_TYPE(SessionCancelledNotification)
SKILLBRIDGE_NOTIFICATION_TYPE(ReviewReceivedNotification)
#undef SKILLBRIDGE_NOTIFICATION_TYPE
}
