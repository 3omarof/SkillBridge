#pragma once
#include "../services/AuthService.h"
#include <drogon/drogon.h>
namespace skillbridge { class AuthFilter { public: explicit AuthFilter(std::shared_ptr<AuthService>s):service_(std::move(s)){} User authenticate(const drogon::HttpRequestPtr&)const; private:std::shared_ptr<AuthService>service_; }; }
