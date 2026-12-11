#pragma once
#include "../../models/DomainEvent.h"
#include "../../models/Notification.h"
#include <memory>
namespace skillbridge {
class NotificationCreator {
 public:
 virtual ~NotificationCreator()=default;
 virtual std::unique_ptr<Notification> createNotification(const DomainEvent&)const=0;
};
}
