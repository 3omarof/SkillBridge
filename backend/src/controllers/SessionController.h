#pragma once
#include "../middleware/AuthFilter.h"
#include "../services/SessionService.h"
namespace skillbridge { class SessionController { public:SessionController(std::shared_ptr<AuthFilter>a,std::shared_ptr<SessionService>s):auth_(std::move(a)),service_(std::move(s)){}void registerRoutes()const;private:std::shared_ptr<AuthFilter>auth_;std::shared_ptr<SessionService>service_;}; }
