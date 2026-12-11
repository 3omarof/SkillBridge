#pragma once
#include "../db/DbSessionProvider.h"
#include "../repositories/ExchangeRequestRepository.h"
#include "../repositories/SessionRepository.h"
#include "../repositories/UserRepository.h"
#include "../patterns/observer/NotificationManager.h"
#include <memory>
#include <vector>
namespace skillbridge {
class ExchangeRequestService {
 public:
  ExchangeRequestService(std::shared_ptr<DbSessionProvider>,std::shared_ptr<UserRepository>,std::shared_ptr<ExchangeRequestRepository>,std::shared_ptr<SessionRepository>,std::shared_ptr<NotificationManager>);
  ExchangeRequest create(std::int64_t sender,std::int64_t receiver,const std::string& message) const;
  std::vector<ExchangeRequest> list(std::int64_t userId,bool incoming) const;
  std::vector<ExchangeRequest> listAdmin(const std::string&status)const{return requests_->listAdmin(status);}
  ExchangeRequest transition(std::int64_t requestId,std::int64_t actorId,const std::string& action) const;
  std::vector<std::string> allowedActions(const ExchangeRequest&,std::int64_t actorId)const;
 private: std::shared_ptr<DbSessionProvider> db_; std::shared_ptr<UserRepository> users_; std::shared_ptr<ExchangeRequestRepository> requests_; std::shared_ptr<SessionRepository> sessions_; std::shared_ptr<NotificationManager> notifications_;
};
}
