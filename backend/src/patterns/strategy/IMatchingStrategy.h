#pragma once
#include "../../models/MatchResult.h"
namespace skillbridge { class IMatchingStrategy {public:virtual ~IMatchingStrategy()=default;virtual MatchResult computeMatch(const UserSkillProfile&me,const UserSkillProfile&candidate)const=0;}; }
