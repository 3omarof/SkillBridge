#pragma once
#include "../../models/ExchangeContext.h"
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace skillbridge {
class IExchangeState {
 public:
 virtual ~IExchangeState()=default;
 virtual std::unique_ptr<IExchangeState>accept(const ExchangeContext&,std::int64_t)const=0;
 virtual std::unique_ptr<IExchangeState>reject(const ExchangeContext&,std::int64_t)const=0;
 virtual std::unique_ptr<IExchangeState>cancel(const ExchangeContext&,std::int64_t)const=0;
 virtual std::unique_ptr<IExchangeState>complete(const ExchangeContext&,std::int64_t)const=0;
 virtual const char*name()const noexcept=0;
 virtual std::vector<std::string> allowedActions(const ExchangeContext&,std::int64_t)const=0;
 virtual bool isAccepted()const noexcept{return false;}
 virtual bool isCompleted()const noexcept{return false;}
};
}
