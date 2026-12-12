#include "JwtService.h"
#include <jwt-cpp/jwt.h>
#include <chrono>
#include <stdexcept>
#include <utility>
namespace skillbridge {
JwtService::JwtService(std::string s):secret_(std::move(s)){if(secret_.size()<32)throw std::invalid_argument("JWT secret must be at least 32 characters");}
std::string JwtService::issue(std::int64_t id)const{using namespace std::chrono;return jwt::create().set_subject(std::to_string(id)).set_expires_at(system_clock::now()+hours(24)).sign(jwt::algorithm::hs256{secret_});}
std::int64_t JwtService::verify(const std::string&t)const{try{auto d=jwt::decode(t);jwt::verify().allow_algorithm(jwt::algorithm::hs256{secret_}).verify(d);auto s=d.get_subject();std::size_t n=0;auto id=std::stoll(s,&n);if(n!=s.size()||id<=0)throw std::runtime_error("invalid subject");return id;}catch(const std::exception&){throw std::invalid_argument("Invalid or expired bearer token");}}
}
