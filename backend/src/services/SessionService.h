#pragma once
#include "../db/DbSessionProvider.h"
#include "../repositories/ExchangeRequestRepository.h"
#include "../repositories/SessionRepository.h"
#include "../patterns/observer/NotificationManager.h"
#include <memory>
namespace skillbridge { class SessionService { public: SessionService(std::shared_ptr<DbSessionProvider>,std::shared_ptr<ExchangeRequestRepository>,std::shared_ptr<SessionRepository>,std::shared_ptr<NotificationManager>); LearningSession create(std::int64_t,const LearningSession&)const; std::vector<LearningSession>list(std::int64_t,bool)const; LearningSession get(std::int64_t,std::int64_t)const; LearningSession update(std::int64_t,std::int64_t,const LearningSession&)const; LearningSession changeStatus(std::int64_t,std::int64_t,const std::string&)const; private:std::shared_ptr<DbSessionProvider>db_;std::shared_ptr<ExchangeRequestRepository>requests_;std::shared_ptr<SessionRepository>sessions_;std::shared_ptr<NotificationManager>notifications_; }; }
