#pragma once
#include "INotificationRepository.h"
#include "../db/DbSessionProvider.h"
#include <memory>
namespace skillbridge {
class NotificationRepository final:public INotificationRepository {
 public:
 explicit NotificationRepository(std::shared_ptr<DbSessionProvider>db):db_(std::move(db)){}
 void save(Notification&)override;
 std::vector<Notification>listForUser(std::int64_t,int,int)const override;
 std::int64_t unreadCount(std::int64_t)const override;
 std::int64_t countForUser(std::int64_t)const override;
 bool markRead(std::int64_t,std::int64_t)override;
 std::int64_t markAllRead(std::int64_t)override;
 private:std::shared_ptr<DbSessionProvider>db_;
};
}
