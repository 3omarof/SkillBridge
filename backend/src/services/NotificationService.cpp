#include "NotificationService.h"
namespace skillbridge {
std::vector<Notification>NotificationService::list(std::int64_t u,int p,int n)const{if(p<1||n<1||n>100)throw ValidationException("page must be positive and pageSize must be 1..100");return repository_->listForUser(u,p,n);}
std::int64_t NotificationService::unreadCount(std::int64_t u)const{return repository_->unreadCount(u);}
void NotificationService::markRead(std::int64_t id,std::int64_t u)const{if(id<=0)throw ValidationException("Notification id must be positive");if(!repository_->markRead(id,u))throw NotFoundException("Notification not found","NOTIFICATION_NOT_FOUND");}
std::int64_t NotificationService::markAllRead(std::int64_t u)const{return repository_->markAllRead(u);}
}
