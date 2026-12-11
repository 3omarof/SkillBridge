#pragma once
#include "IObserver.h"
#include "../factory/NotificationCreatorRegistry.h"
#include "../../repositories/INotificationRepository.h"
#include <memory>
namespace skillbridge {
class UserNotificationObserver final:public IObserver {
 public:
 UserNotificationObserver(std::shared_ptr<INotificationRepository>,std::shared_ptr<NotificationCreatorRegistry>);
 void onEvent(const DomainEvent&)override;
 private:
 std::shared_ptr<INotificationRepository> repository_;
 std::shared_ptr<NotificationCreatorRegistry> registry_;
};
}
