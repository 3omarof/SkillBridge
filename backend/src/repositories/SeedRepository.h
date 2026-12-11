#pragma once
#include "../db/DbSessionProvider.h"
#include <memory>
#include <string>
namespace skillbridge {
class SeedRepository {
 public:
 explicit SeedRepository(std::shared_ptr<DbSessionProvider> db):db_(std::move(db)){}
 std::shared_ptr<DbSessionProvider> dbSession()const{return db_;}
 bool usersEmpty()const; bool hasAdmin()const;
 void runCatalog(const std::string&)const;
 void insertAdmin(const std::string&,const std::string&)const;
 std::int64_t insertSampleUser(const std::string&,const std::string&,const std::string&,const std::string&,const std::string&,const std::string&)const;
 void addOffered(std::int64_t,const std::string&,const std::string&,const std::string&)const;
 void addWanted(std::int64_t,const std::string&,const std::string&,const std::string&)const;
 private:std::shared_ptr<DbSessionProvider>db_;
};
}
