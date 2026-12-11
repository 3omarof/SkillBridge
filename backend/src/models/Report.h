#pragma once
#include <cstdint>
#include <string>
namespace skillbridge {struct Report{std::int64_t id{},reporterId{},reportedUserId{};std::string reason,status{"Open"},adminNote,createdAt;};}
