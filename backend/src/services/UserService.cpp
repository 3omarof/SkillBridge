#include "UserService.h"
namespace skillbridge {
std::vector<User>UserService::browse(const std::string&q,std::int64_t skill,std::int64_t cat,int p,int n)const{if(p<1||n<1||n>100)throw ValidationException("page must be positive and pageSize must be 1..100");return repository_.listPublic(q,skill,cat,p,n);}
std::int64_t UserService::countBrowse(const std::string&q,std::int64_t skill,std::int64_t cat)const{return repository_.countPublic(q,skill,cat);}
User UserService::update(std::int64_t id,const std::string&name,const std::string&bio,const std::string&location,const std::string&level)const{
 if(name.empty()||name.size()>120)throw ValidationException("full_name must be between 1 and 120 characters");
 if(bio.size()>2000||location.size()>200)throw ValidationException("bio or location is too long");
 if(level!="Beginner"&&level!="Intermediate"&&level!="Advanced")throw ValidationException("experience_level must be Beginner, Intermediate, or Advanced");
 if(!repository_.findById(id)) throw NotFoundException("User not found");
 repository_.updateProfile(id,name,bio,location,level);
 return *repository_.findById(id);
}
void UserService::updateAvatarPath(std::int64_t id,const std::string&path)const{if(!repository_.findById(id))throw NotFoundException("User not found");repository_.updateAvatarPath(id,path);}
}
