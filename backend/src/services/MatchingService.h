#pragma once
#include "../repositories/UserRepository.h"
#include "../repositories/SkillRepository.h"
#include "../patterns/strategy/IMatchingStrategy.h"
#include <memory>
namespace skillbridge { class MatchingService {public:MatchingService(std::shared_ptr<UserRepository>,std::shared_ptr<SkillRepository>,std::shared_ptr<IMatchingStrategy>);std::vector<MatchResult>matches(std::int64_t,std::shared_ptr<IMatchingStrategy> strategy = {})const;MatchResult match(std::int64_t,std::int64_t,std::shared_ptr<IMatchingStrategy> strategy = {})const;private:std::shared_ptr<UserRepository>users_;std::shared_ptr<SkillRepository>skills_;std::shared_ptr<IMatchingStrategy>default_;}; }
