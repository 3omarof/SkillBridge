#include "Seeder.h"
#include "../db/TransactionScope.h"
#include "../utils/PasswordHasher.h"
#include <drogon/drogon.h>
#include <fstream>
#include <json/reader.h>
#include <stdexcept>
namespace skillbridge {
namespace {
Json::Value readJson(const std::string&p){std::ifstream f(p);if(!f)throw std::runtime_error("Cannot read sample users: "+p);Json::CharReaderBuilder b;Json::Value v;std::string e;if(!Json::parseFromStream(b,f,&v,&e))throw std::runtime_error("Invalid sample users JSON: "+e);return v;}
std::string value(const Json::Value&v,const char*k){return v.isMember(k)&&v[k].isString()?v[k].asString():"";}
}
void Seeder::run(const std::string&ae,const std::string&ap,const std::string&sp,bool samples,const std::string&catalog,const std::string&users)const{
 TransactionScope tx(repository_.dbSession());
 const bool emptyAtStart=repository_.usersEmpty();
 repository_.runCatalog(catalog);
 if(!repository_.hasAdmin()){
  if(ae.empty()||ap.empty())LOG_WARN<<"SKILLBRIDGE_ADMIN_EMAIL/PASSWORD missing; admin seeding skipped";
  else repository_.insertAdmin(ae,PasswordHasher::hash(ap));
 }
 if(emptyAtStart&&samples){
  const auto data=readJson(users);const auto hash=PasswordHasher::hash(sp.empty()?"SkillBridge-Local-Seed-2026!":sp);
  for(const auto&u:data["users"]){
   auto id=repository_.insertSampleUser(value(u,"full_name"),value(u,"email"),hash,value(u,"bio"),value(u,"location"),value(u,"experience_level"));
   for(const auto&s:u["offered_skills"])repository_.addOffered(id,value(s,"skill"),value(s,"category"),value(s,"proficiency"));
   for(const auto&s:u["wanted_skills"])repository_.addWanted(id,value(s,"skill"),value(s,"category"),value(s,"desired_level"));
  }
 }
 tx.commit();
}
}
