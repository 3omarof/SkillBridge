#pragma once
#include <map>
#include <set>
#include <string>
#include <vector>
#include <cstdint>
namespace skillbridge {namespace SessionStatus {inline constexpr char Scheduled[]="Scheduled";inline constexpr char InProgress[]="InProgress";inline constexpr char Completed[]="Completed";inline constexpr char Cancelled[]="Cancelled";inline const std::map<std::string,std::set<std::string>>&transitions(){static const std::map<std::string,std::set<std::string>>t{{Scheduled,{InProgress,Cancelled}},{InProgress,{Completed,Cancelled}},{Completed,{}},{Cancelled,{}}};return t;}inline bool allows(const std::string&from,const std::string&to){const auto&t=transitions();auto i=t.find(from);return i!=t.end()&&i->second.count(to)!=0;}inline std::vector<std::string>allowedStatusTransitions(const std::string&status,std::int64_t actor,std::int64_t teacher,std::int64_t learner){if(actor!=teacher&&actor!=learner)return {};const auto i=transitions().find(status);if(i==transitions().end())return {};return {i->second.begin(),i->second.end()};}}}
