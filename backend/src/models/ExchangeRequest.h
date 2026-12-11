#pragma once
#include "../patterns/state/IExchangeState.h"
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace skillbridge {
class ExchangeRequest {
 public:
 ExchangeRequest()=default;
 ExchangeRequest(std::int64_t,std::int64_t,std::int64_t,std::string,std::unique_ptr<IExchangeState>);
 ~ExchangeRequest();
 ExchangeRequest(ExchangeRequest&&)noexcept;
 ExchangeRequest&operator=(ExchangeRequest&&)noexcept;
 ExchangeRequest(const ExchangeRequest&)=delete;
 ExchangeRequest&operator=(const ExchangeRequest&)=delete;
 std::int64_t id{},senderId{},receiverId{};
 std::string message,createdAt,updatedAt;
 const char*statusName()const noexcept{return state_->name();}
 bool isAccepted()const noexcept{return state_->isAccepted();}
 bool isCompleted()const noexcept{return state_->isCompleted();}
 std::vector<std::string> allowedActions(const ExchangeContext&,std::int64_t)const;
 void accept(const ExchangeContext&,std::int64_t);
 void reject(const ExchangeContext&,std::int64_t);
 void cancel(const ExchangeContext&,std::int64_t);
 void complete(const ExchangeContext&,std::int64_t);
 private:std::unique_ptr<IExchangeState>state_;
};
}
