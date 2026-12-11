#pragma once
#include <cstdint>
#include <string>
namespace skillbridge {struct Review{std::int64_t id{},exchangeRequestId{},reviewerId{},revieweeId{};int rating{};std::string comment,createdAt;};}
