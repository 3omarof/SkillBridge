#pragma once
#include "../db/DbSessionProvider.h"
#include "../models/User.h"
#include <memory>
#include <optional>
#include <vector>
namespace skillbridge {
class UserRepository {
 public:
  explicit UserRepository(std::shared_ptr<DbSessionProvider> db):db_(std::move(db)){}
  std::optional<User> findByEmail(const std::string& email) const;
  std::optional<User> findById(std::int64_t id) const;
  std::vector<User> listPublic(const std::string&,std::int64_t,std::int64_t,int,int)const;
  std::vector<User> listAdmin(int,int)const;
  std::int64_t countPublic(const std::string&,std::int64_t,std::int64_t)const;
  std::int64_t countAdmin()const;
  User create(const std::string&,const std::string&,const std::string&) const;
  void updateProfile(std::int64_t,const std::string&,const std::string&,const std::string&,const std::string&)const;
  void setStatus(std::int64_t,const std::string&)const;
  void updateAvatarPath(std::int64_t,const std::string&)const;
 private: std::shared_ptr<DbSessionProvider> db_;
};
}
