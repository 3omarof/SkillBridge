#pragma once
#include "../middleware/AuthFilter.h"
#include "../middleware/AdminFilter.h"
#include "../services/ReportService.h"
namespace skillbridge {class ReportController{public:ReportController(std::shared_ptr<AuthFilter>a,std::shared_ptr<AdminFilter>ad,std::shared_ptr<ReportService>s):auth_(std::move(a)),admin_(std::move(ad)),service_(std::move(s)){}void registerRoutes()const;private:std::shared_ptr<AuthFilter>auth_;std::shared_ptr<AdminFilter>admin_;std::shared_ptr<ReportService>service_;};}
