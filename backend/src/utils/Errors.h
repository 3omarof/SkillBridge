#pragma once
#include <stdexcept>
#include <string>
#include <utility>
namespace skillbridge {
class AppException:public std::runtime_error{public:AppException(int s,std::string c,std::string m):std::runtime_error(std::move(m)),status_(s),code_(std::move(c)){}int status()const noexcept{return status_;}const std::string&code()const noexcept{return code_;}private:int status_;std::string code_;};
class ValidationException:public AppException{public:explicit ValidationException(std::string m,std::string c="VALIDATION_ERROR"):AppException(400,std::move(c),std::move(m)){}};
class UnauthorizedException:public AppException{public:explicit UnauthorizedException(std::string m="Authentication required",std::string c="UNAUTHENTICATED"):AppException(401,std::move(c),std::move(m)){}};
class ForbiddenException:public AppException{public:explicit ForbiddenException(std::string m="Forbidden",std::string c="FORBIDDEN"):AppException(403,std::move(c),std::move(m)){}};
class NotFoundException:public AppException{public:explicit NotFoundException(std::string m="Not found",std::string c="NOT_FOUND"):AppException(404,std::move(c),std::move(m)){}};
class ConflictException:public AppException{public:explicit ConflictException(std::string m,std::string c="CONFLICT"):AppException(409,std::move(c),std::move(m)){}};
class InvalidTransitionException:public ConflictException{public:explicit InvalidTransitionException(std::string m,std::string c="INVALID_TRANSITION"):ConflictException(std::move(m),std::move(c)){}};
}
