#pragma once
#include <cstdint>
#include <string>
namespace skillbridge { class JwtService { public: explicit JwtService(std::string); std::string issue(std::int64_t)const; std::int64_t verify(const std::string&)const; private: std::string secret_; }; }
