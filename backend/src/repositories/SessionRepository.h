#pragma once
#include "../db/DbSessionProvider.h"
#include "../models/LearningSession.h"
#include <memory>
#include <string>
#include <vector>
namespace skillbridge { class SessionRepository { public: explicit SessionRepository(std::shared_ptr<DbSessionProvider>d):db_(std::move(d)){} bool hasCompletedSession(std::int64_t exchangeId)const; std::vector<LearningSession> cancelOpenForExchange(std::int64_t exchangeId)const; bool teacherOffersSkill(std::int64_t teacher,std::int64_t skill)const; bool validFutureUtc(const std::string&value)const; LearningSession create(const LearningSession&)const; LearningSession find(std::int64_t)const; std::vector<LearningSession> list(std::int64_t,bool)const; void update(const LearningSession&)const; void setStatus(std::int64_t,const std::string&)const; private:std::shared_ptr<DbSessionProvider>db_; }; }
