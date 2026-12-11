#include "MatchingStrategies.h"
#include <algorithm>
#include <cmath>
#include <unordered_set>
namespace skillbridge { namespace {
MatchResult base(const UserSkillProfile&a,const UserSkillProfile&b){MatchResult r;r.user=b.user;std::unordered_set<std::int64_t>wanted;for(const auto&s:a.wanted)wanted.insert(s.skillId);for(const auto&s:b.offered)if(wanted.count(s.skillId))r.canLearn.push_back(s);std::unordered_set<std::int64_t>theirWanted;for(const auto&s:b.wanted)theirWanted.insert(s.skillId);for(const auto&s:a.offered)if(theirWanted.count(s.skillId))r.canTeach.push_back(s);r.isMutual=!r.canLearn.empty()&&!r.canTeach.empty();return r;}
double weight(const std::string&x){if(x=="Advanced")return 1.0;if(x=="Intermediate")return 2.0/3.0;return 1.0/3.0;}
int roundScore(double score){score=std::max(0.0,std::min(100.0,score));return static_cast<int>(std::lround(score));}
}
MatchResult MutualSkillMatchingStrategy::computeMatch(const UserSkillProfile&a,const UserSkillProfile&b)const{auto r=base(a,b);const double l=a.wanted.empty()?0.0:50.0*r.canLearn.size()/a.wanted.size();const double t=b.wanted.empty()?0.0:50.0*r.canTeach.size()/b.wanted.size();r.score=roundScore((r.canLearn.empty()||r.canTeach.empty()?0.5:1.0)*(l+t));return r;}
MatchResult WeightedSkillMatchingStrategy::computeMatch(const UserSkillProfile&a,const UserSkillProfile&b)const{auto r=base(a,b);double l=0,t=0;for(const auto&s:r.canLearn)l+=weight(s.level);for(const auto&s:r.canTeach)t+=weight(s.level);l=a.wanted.empty()?0.0:50.0*l/a.wanted.size();t=b.wanted.empty()?0.0:50.0*t/b.wanted.size();r.score=roundScore((r.canLearn.empty()||r.canTeach.empty()?0.5:1.0)*(l+t));return r;}
}
