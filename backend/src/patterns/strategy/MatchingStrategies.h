#pragma once
#include "IMatchingStrategy.h"
namespace skillbridge { class MutualSkillMatchingStrategy final:public IMatchingStrategy{public:MatchResult computeMatch(const UserSkillProfile&,const UserSkillProfile&)const override;}; class WeightedSkillMatchingStrategy final:public IMatchingStrategy{public:MatchResult computeMatch(const UserSkillProfile&,const UserSkillProfile&)const override;}; }
