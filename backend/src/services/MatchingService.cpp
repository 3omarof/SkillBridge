#include "MatchingService.h"
#include "../utils/Errors.h"
#include <algorithm>
#include <stdexcept>
namespace skillbridge {
MatchingService::MatchingService(std::shared_ptr<UserRepository>u,std::shared_ptr<SkillRepository>s,std::shared_ptr<IMatchingStrategy>m):users_(std::move(u)),skills_(std::move(s)),default_(std::move(m)){if(!default_)throw std::invalid_argument("Default matching strategy required");}
std::vector<MatchResult>MatchingService::matches(std::int64_t id,std::shared_ptr<IMatchingStrategy>strategy)const{auto user=users_->findById(id);if(!user||user->role!="user"||user->status!="active")throw NotFoundException("User not found");if(!strategy)strategy=default_;UserSkillProfile me{*user,skills_->userSkills(id,true),skills_->userSkills(id,false)};auto candidates=users_->listPublic("",0,0,1,100000);std::vector<MatchResult>out;for(const auto&candidate:candidates){if(candidate.id==id||candidate.role!="user"||candidate.status!="active")continue;UserSkillProfile profile{candidate,skills_->userSkills(candidate.id,true),skills_->userSkills(candidate.id,false)};auto result=strategy->computeMatch(me,profile);if(result.score>0)out.push_back(std::move(result));}std::sort(out.begin(),out.end(),[](const auto&a,const auto&b){return a.score!=b.score?a.score>b.score:a.user.id<b.user.id;});return out;}
MatchResult MatchingService::match(std::int64_t id,std::int64_t other,std::shared_ptr<IMatchingStrategy>s)const{for(auto&r:matches(id,std::move(s)))if(r.user.id==other)return r;throw NotFoundException("Match not found");}
}
