#pragma once
#include "../repositories/UserRepository.h"
#include "../utils/Errors.h"
namespace skillbridge {
class UserService{
 public:explicit UserService(UserRepository r):repository_(std::move(r)){}
 std::optional<User>get(std::int64_t id)const{return repository_.findById(id);}
 std::vector<User>browse(const std::string&,std::int64_t,std::int64_t,int,int)const;
 std::int64_t countBrowse(const std::string&,std::int64_t,std::int64_t)const;
 User update(std::int64_t,const std::string&,const std::string&,const std::string&,const std::string&)const;
 void updateAvatarPath(std::int64_t,const std::string&)const;
 private:UserRepository repository_;
};
}
