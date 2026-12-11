#pragma once
#include "../repositories/UserRepository.h"
#include "../utils/Errors.h"
namespace skillbridge {
class AdminService{
 public:explicit AdminService(UserRepository r):repository_(std::move(r)){}
 std::vector<User>users(int p,int n)const;
 void setUserStatus(const User&actor,std::int64_t target,const std::string&status)const;
 private:UserRepository repository_;
};
}
