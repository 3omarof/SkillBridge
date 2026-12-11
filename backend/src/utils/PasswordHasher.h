#pragma once
#include <string>
namespace skillbridge { class PasswordHasher { public: static std::string hash(const std::string&); static bool verify(const std::string&,const std::string&) noexcept; }; }
