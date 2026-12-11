#include "ErrorMapper.h"
namespace skillbridge {
ErrorMapping ErrorMapper::map(const std::exception&e)noexcept{if(auto*a=dynamic_cast<const AppException*>(&e))return{a->status(),a->code(),a->what()};return{500,"INTERNAL_ERROR","Unexpected server error"};}
Json::Value ErrorMapper::body(const std::exception&e){const auto m=map(e);Json::Value j;j["error"]["code"]=m.code;j["error"]["message"]=m.message;return j;}
}
