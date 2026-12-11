#include "AdminFilter.h"
#include "../utils/Errors.h"
namespace skillbridge { void AdminFilter::authorize(const User&u)const{if(u.role!="admin")throw ForbiddenException("Administrator access required","ADMIN_REQUIRED");} }
