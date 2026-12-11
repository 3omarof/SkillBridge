#pragma once
#include "IMatchingStrategy.h"
#include "../../utils/Errors.h"
#include <map>
#include <memory>
namespace skillbridge { class StrategyRegistry {public:void registerStrategy(const std::string&,std::shared_ptr<IMatchingStrategy>);std::shared_ptr<IMatchingStrategy>get(const std::string&)const;private:std::map<std::string,std::shared_ptr<IMatchingStrategy>>strategies_;}; }
