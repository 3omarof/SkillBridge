#include "UserNotificationObserver.h"
#include <drogon/drogon.h>
#include <stdexcept>
namespace skillbridge {
UserNotificationObserver::UserNotificationObserver(std::shared_ptr<INotificationRepository>r,std::shared_ptr<NotificationCreatorRegistry>g):repository_(std::move(r)),registry_(std::move(g)){if(!repository_||!registry_)throw std::invalid_argument("Notification observer dependencies are required");}
void UserNotificationObserver::onEvent(const DomainEvent&e){LOG_DEBUG<<"Observer received event="<<e.type<<" recipient="<<e.recipientId;auto n=registry_->create(e);repository_->save(*n);LOG_DEBUG<<"Notification saved event="<<e.type<<" notificationId="<<n->id;}
}
