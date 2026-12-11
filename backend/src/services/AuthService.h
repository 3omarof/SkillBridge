#pragma once
#include "../repositories/UserRepository.h"
#include "../utils/JwtService.h"
#include "../utils/Errors.h"
namespace skillbridge {
struct AuthResult{User user;std::string token;};
using ConflictError=ConflictException;
using UnauthorizedError=UnauthorizedException;
using ForbiddenError=ForbiddenException;
class AuthService {
 public:
  AuthService(UserRepository users,std::string secret);
  AuthResult registerUser(const std::string&,const std::string&,const std::string&)const;
  AuthResult login(const std::string&,const std::string&)const;
  User authenticate(const std::string& bearerToken)const;
 private:
  UserRepository users_;JwtService jwt_;
};
}
