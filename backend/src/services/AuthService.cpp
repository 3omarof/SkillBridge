#include "AuthService.h"
#include "../utils/PasswordHasher.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>
namespace skillbridge {
namespace {
std::string trim(std::string s){auto p=[](unsigned char c){return !std::isspace(c);};s.erase(s.begin(),std::find_if(s.begin(),s.end(),p));s.erase(std::find_if(s.rbegin(),s.rend(),p).base(),s.end());return s;}
std::string lowercase(std::string s){std::transform(s.begin(),s.end(),s.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});return s;}
}
AuthService::AuthService(UserRepository u,std::string s):users_(std::move(u)),jwt_(std::move(s)){}
AuthResult AuthService::registerUser(const std::string&n0,const std::string&e0,const std::string&p)const{
 auto n=trim(n0),e=lowercase(trim(e0));if(n.empty()||e.find('@')==std::string::npos||e.find('.')==std::string::npos||p.size()<8)throw ValidationException("Provide full name, a valid email, and password of at least 8 characters");
 if(users_.findByEmail(e))throw ConflictError("Email is already registered","EMAIL_TAKEN");
 auto h=PasswordHasher::hash(p);
 try{auto u=users_.create(n,e,h);return{u,jwt_.issue(u.id)};}catch(const std::domain_error&){throw ConflictError("Email is already registered","EMAIL_TAKEN");}
}
AuthResult AuthService::login(const std::string&e0,const std::string&p)const{
 auto u=users_.findByEmail(lowercase(trim(e0)));if(!u||!PasswordHasher::verify(u->passwordHash,p))throw UnauthorizedError("Invalid email or password","INVALID_CREDENTIALS");
 if(u->status!="active")throw ForbiddenError("Account is suspended","ACCOUNT_SUSPENDED");
 return{*u,jwt_.issue(u->id)};
}
User AuthService::authenticate(const std::string&t)const{
 std::int64_t id;try{id=jwt_.verify(t);}catch(...){throw UnauthorizedError("Invalid or expired bearer token","INVALID_TOKEN");}
 auto u=users_.findById(id);if(!u)throw UnauthorizedError("User no longer exists","INVALID_TOKEN");
 if(u->status!="active")throw ForbiddenError("Account is suspended","ACCOUNT_SUSPENDED");
 return *u;
}
}
