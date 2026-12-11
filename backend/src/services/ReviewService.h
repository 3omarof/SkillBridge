#pragma once
#include "../db/DbSessionProvider.h"
#include "../repositories/ExchangeRequestRepository.h"
#include "../repositories/ReviewRepository.h"
#include "../patterns/observer/NotificationManager.h"
namespace skillbridge {class ReviewService{public:ReviewService(std::shared_ptr<DbSessionProvider>,std::shared_ptr<ExchangeRequestRepository>,std::shared_ptr<ReviewRepository>,std::shared_ptr<NotificationManager>);Review create(std::int64_t,std::int64_t,int,const std::string&)const;std::vector<Review>list(std::int64_t)const;private:std::shared_ptr<DbSessionProvider>db_;std::shared_ptr<ExchangeRequestRepository>requests_;std::shared_ptr<ReviewRepository>reviews_;std::shared_ptr<NotificationManager>notifications_;};}
