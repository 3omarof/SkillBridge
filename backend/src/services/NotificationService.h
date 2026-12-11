#pragma once
#include "../repositories/INotificationRepository.h"
#include "../utils/Errors.h"
#include <memory>
namespace skillbridge {
class NotificationService {
 public:
 explicit NotificationService(std::shared_ptr<INotificationRepository>r):repository_(std::move(r)){}
 std::vector<Notification>list(std::int64_t,int,int)const;
 std::int64_t count(std::int64_t userId)const{return repository_->countForUser(userId);}
 std::int64_t unreadCount(std::int64_t)const;
 void markRead(std::int64_t,std::int64_t)const;
 std::int64_t markAllRead(std::int64_t)const;
 private:std::shared_ptr<INotificationRepository>repository_;
};
}
