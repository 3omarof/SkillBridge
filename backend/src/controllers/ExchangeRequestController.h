#pragma once
#include "../middleware/AuthFilter.h"
#include "../middleware/AdminFilter.h"
#include "../services/ExchangeRequestService.h"
#include <memory>
namespace skillbridge { class ExchangeRequestController { public: ExchangeRequestController(std::shared_ptr<AuthFilter>a,std::shared_ptr<ExchangeRequestService>s,std::shared_ptr<AdminFilter>ad={}):auth_(std::move(a)),service_(std::move(s)),admin_(std::move(ad)){} void registerRoutes()const; private:std::shared_ptr<AuthFilter>auth_;std::shared_ptr<ExchangeRequestService>service_;std::shared_ptr<AdminFilter>admin_; }; }
