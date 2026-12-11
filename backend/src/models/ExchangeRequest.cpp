#include "ExchangeRequest.h"
#include <stdexcept>
#include <utility>
namespace skillbridge {
ExchangeRequest::ExchangeRequest(std::int64_t i,std::int64_t s,std::int64_t r,std::string m,std::unique_ptr<IExchangeState>st):id(i),senderId(s),receiverId(r),message(std::move(m)),state_(std::move(st)){if(!state_)throw std::invalid_argument("Exchange state is required");}
ExchangeRequest::~ExchangeRequest()=default;
ExchangeRequest::ExchangeRequest(ExchangeRequest&&)noexcept=default;
ExchangeRequest&ExchangeRequest::operator=(ExchangeRequest&&)noexcept=default;
void ExchangeRequest::accept(const ExchangeContext&c,std::int64_t a){state_=state_->accept(c,a);}
void ExchangeRequest::reject(const ExchangeContext&c,std::int64_t a){state_=state_->reject(c,a);}
void ExchangeRequest::cancel(const ExchangeContext&c,std::int64_t a){state_=state_->cancel(c,a);}
void ExchangeRequest::complete(const ExchangeContext&c,std::int64_t a){state_=state_->complete(c,a);}
std::vector<std::string>ExchangeRequest::allowedActions(const ExchangeContext&c,std::int64_t a)const{return state_->allowedActions(c,a);}
}
