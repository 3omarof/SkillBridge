#include "AuthFilter.h"
#include "../utils/Errors.h"
namespace skillbridge {
User AuthFilter::authenticate(const drogon::HttpRequestPtr&r)const{const auto&h=r->getHeader("authorization");const std::string p="Bearer ";if(h.rfind(p,0)!=0)throw UnauthorizedException("Bearer token required","INVALID_TOKEN");auto u=service_->authenticate(h.substr(p.size()));r->attributes()->insert("user_id",u.id);r->attributes()->insert("user_role",u.role);return u;}
}
