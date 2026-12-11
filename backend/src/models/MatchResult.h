#pragma once
#include "User.h"
#include "Skill.h"
#include <vector>
namespace skillbridge { struct UserSkillProfile { User user;std::vector<UserSkill>offered,wanted; }; struct MatchResult { User user;int score{};std::vector<UserSkill>canLearn,canTeach;bool isMutual{}; }; }
