#pragma once
#include "../models/Notification.h"
#include <cstdint>
#include <vector>
namespace skillbridge {
class INotificationRepository {
 public:
 virtual ~INotificationRepository()=default;
 virtual void save(Notification&)=0;
 virtual std::vector<Notification> listForUser(std::int64_t userId,int page,int pageSize)const=0;
 virtual std::int64_t unreadCount(std::int64_t userId)const=0;
 virtual std::int64_t countForUser(std::int64_t userId)const=0;
 virtual bool markRead(std::int64_t notificationId,std::int64_t userId)=0;
 virtual std::int64_t markAllRead(std::int64_t userId)=0;
};
}
