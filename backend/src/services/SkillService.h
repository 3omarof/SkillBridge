#pragma once
#include "../repositories/SkillRepository.h"
#include "../utils/Errors.h"
namespace skillbridge {
class SkillService{
 public:explicit SkillService(SkillRepository r):repository_(std::move(r)){}
 std::vector<Skill>list(const std::string&q,std::optional<std::int64_t>c,int p,int n)const{return repository_.list(q,c,p,n);}
 std::int64_t count(const std::string&q,std::optional<std::int64_t>c)const{return repository_.count(q,c);}
 std::vector<SkillCategory>categories()const{return repository_.categories();}
 std::vector<UserSkill>userSkills(std::int64_t u,bool offered)const{return repository_.userSkills(u,offered);}
 void add(std::int64_t,std::int64_t,const std::string&,bool)const;
 void remove(std::int64_t,std::int64_t,bool)const;
 std::int64_t create(const std::string&,std::int64_t)const;
 void update(std::int64_t,const std::string&,std::int64_t)const;
 void deleteSkill(std::int64_t)const;
 void createCategory(const std::string&)const;

 private:SkillRepository repository_;
};
}
