#include "SkillService.h"
#include <stdexcept>
namespace skillbridge {
namespace {bool valid(const std::string&s){return s=="Beginner"||s=="Intermediate"||s=="Advanced";}}
void SkillService::add(std::int64_t u,std::int64_t id,const std::string&level,bool offered)const{
 if(!valid(level))throw ValidationException("Level must be Beginner, Intermediate, or Advanced");
 if(!repository_.exists(id))throw NotFoundException("Skill not found","SKILL_NOT_FOUND");
 if(repository_.contains(u,id,offered))throw ConflictException("Skill already added","SKILL_ALREADY_ADDED");
 try{repository_.add(u,id,level,offered);}catch(const std::domain_error&){throw ConflictException("Skill already added","SKILL_ALREADY_ADDED");}
}
void SkillService::remove(std::int64_t u,std::int64_t id,bool offered)const{repository_.remove(u,id,offered);}
std::int64_t SkillService::create(const std::string&n,std::int64_t c)const{if(n.empty()||n.size()>120)throw ValidationException("Skill name must be 1..120 characters");if(!repository_.categoryExists(c))throw NotFoundException("Skill category not found","CATEGORY_NOT_FOUND");try{return repository_.createSkill(n,c);}catch(const std::domain_error&){throw ConflictException("Skill already exists in category","SKILL_EXISTS");}}
void SkillService::update(std::int64_t id,const std::string&n,std::int64_t c)const{if(!repository_.exists(id))throw NotFoundException("Skill not found","SKILL_NOT_FOUND");if(!repository_.categoryExists(c))throw NotFoundException("Skill category not found","CATEGORY_NOT_FOUND");if(n.empty()||n.size()>120)throw ValidationException("Skill name must be 1..120 characters");try{repository_.updateSkill(id,n,c);}catch(const std::domain_error&){throw ConflictException("Skill already exists in category","SKILL_EXISTS");}}
void SkillService::deleteSkill(std::int64_t id)const{if(!repository_.exists(id))throw NotFoundException("Skill not found","SKILL_NOT_FOUND");if(repository_.inUse(id))throw ConflictException("Skill is still assigned to users","SKILL_IN_USE");repository_.deleteSkill(id);}
void SkillService::createCategory(const std::string&n)const{if(n.empty()||n.size()>80)throw ValidationException("Category name must be 1..80 characters");try{repository_.createCategory(n);}catch(const std::domain_error&){throw ConflictException("Category already exists","CATEGORY_EXISTS");}}
}
