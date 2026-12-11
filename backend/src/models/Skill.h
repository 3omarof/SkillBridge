#pragma once
#include <cstdint>
#include <string>
namespace skillbridge {
struct Skill{std::int64_t id{};std::string name,category;};
struct UserSkill{std::int64_t skillId{};std::string name,category,level;};
struct SkillCategory{std::int64_t id{};std::string name;};
}
