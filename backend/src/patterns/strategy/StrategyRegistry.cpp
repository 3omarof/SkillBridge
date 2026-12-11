#include "StrategyRegistry.h"
#include <stdexcept>
namespace skillbridge {void StrategyRegistry::registerStrategy(const std::string&name,std::shared_ptr<IMatchingStrategy>s){if(name.empty()||!s||!strategies_.emplace(name,std::move(s)).second)throw std::logic_error("Invalid or duplicate strategy registration");}std::shared_ptr<IMatchingStrategy>StrategyRegistry::get(const std::string&name)const{auto i=strategies_.find(name);if(i==strategies_.end())throw ValidationException("Unknown matching strategy");return i->second;}}
