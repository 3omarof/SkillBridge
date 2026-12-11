#pragma once
#include "../middleware/AuthFilter.h"
#include "../patterns/strategy/StrategyRegistry.h"
#include "../services/MatchingService.h"
namespace skillbridge {class MatchingController{public:MatchingController(std::shared_ptr<AuthFilter>a,std::shared_ptr<MatchingService>s,std::shared_ptr<StrategyRegistry>r,std::string d):auth_(std::move(a)),service_(std::move(s)),registry_(std::move(r)),defaultName_(std::move(d)){}void registerRoutes()const;private:std::shared_ptr<AuthFilter>auth_;std::shared_ptr<MatchingService>service_;std::shared_ptr<StrategyRegistry>registry_;std::string defaultName_;};}
