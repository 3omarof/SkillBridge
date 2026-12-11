#pragma once
#include <cstdint>
#include <string>
namespace skillbridge {
struct User { std::int64_t id{}; std::string fullName,email,passwordHash,role{"user"},status{"active"},bio,location,experienceLevel{"Beginner"},profilePicturePath; };
}
