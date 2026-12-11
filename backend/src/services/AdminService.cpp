#include "AdminService.h"
namespace skillbridge {
std::vector<User>AdminService::users(int p,int n)const{if(p<1||n<1||n>100)throw ValidationException("page must be positive and pageSize must be 1..100");return repository_.listAdmin(p,n);}
void AdminService::setUserStatus(const User&a,std::int64_t id,const std::string&s)const{
 if(a.role!="admin")throw ForbiddenException("Administrator access required","ADMIN_REQUIRED");
 if(a.id==id)throw ForbiddenException("An admin cannot suspend or reactivate themselves","CANNOT_CHANGE_SELF");
 auto target=repository_.findById(id);if(!target)throw NotFoundException("User not found");
 if(target->role=="admin")throw ForbiddenException("Administrators cannot change another admin's status","CANNOT_CHANGE_ADMIN");
 if(s!="active"&&s!="suspended")throw ValidationException("status must be active or suspended");
 repository_.setStatus(id,s);
}
}
