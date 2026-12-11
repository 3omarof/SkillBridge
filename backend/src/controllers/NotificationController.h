#pragma once
#include "../middleware/AuthFilter.h"
#include "../services/NotificationService.h"
#include <memory>
namespace skillbridge {
class NotificationController {
 public:
 NotificationController(std::shared_ptr<AuthFilter> auth,std::shared_ptr<NotificationService> service):auth_(std::move(auth)),service_(std::move(service)){}
 void registerRoutes()const;
 private:std::shared_ptr<AuthFilter>auth_;std::shared_ptr<NotificationService>service_;
};
}
