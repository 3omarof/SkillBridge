#pragma once
#include <cstdint>
#include <string>
namespace skillbridge { struct LearningSession { std::int64_t id{},exchangeRequestId{},skillId{},teacherId{},learnerId{};std::string scheduledAt,details,status{"Scheduled"};int durationMinutes{}; }; }
