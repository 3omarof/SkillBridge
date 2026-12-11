#pragma once
#include "Errors.h"
#include <json/json.h>
namespace skillbridge {
struct ErrorMapping{int status;std::string code,message;};
class ErrorMapper{
 public:
  static ErrorMapping map(const std::exception& error)noexcept;
  static Json::Value body(const std::exception& error);
};
}
