#pragma once
#include "../middleware/AuthFilter.h"
#include "../services/ReviewService.h"
namespace skillbridge {class ReviewController{public:ReviewController(std::shared_ptr<AuthFilter>a,std::shared_ptr<ReviewService>s):auth_(std::move(a)),service_(std::move(s)){}void registerRoutes()const;private:std::shared_ptr<AuthFilter>auth_;std::shared_ptr<ReviewService>service_;};}
