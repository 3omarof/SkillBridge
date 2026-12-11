#pragma once
#include "../db/DbSessionProvider.h"
#include "../models/Skill.h"
#include <memory>
#include <optional>
#include <vector>
namespace skillbridge {
class SkillRepository {
 public:
  explicit SkillRepository(std::shared_ptr<DbSessionProvider>db):db_(std::move(db)){}
  std::vector<Skill> list(const std::string&,std::optional<std::int64_t>,int,int)const;
  std::int64_t count(const std::string&,std::optional<std::int64_t>)const;
  std::vector<SkillCategory> categories()const;
  std::vector<UserSkill> userSkills(std::int64_t,bool)const;
  bool exists(std::int64_t)const;
  bool categoryExists(std::int64_t)const;
  std::int64_t createCategory(const std::string&)const;
  std::int64_t createSkill(const std::string&,std::int64_t)const;
  void updateSkill(std::int64_t,const std::string&,std::int64_t)const;
  bool inUse(std::int64_t)const;
  void deleteSkill(std::int64_t)const;

  bool contains(std::int64_t,std::int64_t,bool)const;
  void add(std::int64_t,std::int64_t,const std::string&,bool)const;
  void remove(std::int64_t,std::int64_t,bool)const;
 private:std::shared_ptr<DbSessionProvider>db_;
};
}
