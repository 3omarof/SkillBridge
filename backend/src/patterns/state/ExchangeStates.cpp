#include "ExchangeStates.h"
#include "../../utils/Errors.h"
#include <memory>
namespace skillbridge {
namespace {
void invalid(const char*s,const char*a){throw InvalidTransitionException(std::string("Cannot ")+a+" an exchange request in "+s+" state");}
void participant(const ExchangeContext&c,std::int64_t a){if(a!=c.senderId&&a!=c.receiverId)throw ForbiddenException("Only exchange participants may perform this action","NOT_A_PARTICIPANT");}
}
std::unique_ptr<IExchangeState>PendingState::accept(const ExchangeContext&c,std::int64_t a)const{if(a!=c.receiverId)throw ForbiddenException("Only the receiver can accept","RECEIVER_ONLY");return std::make_unique<AcceptedState>();}
std::unique_ptr<IExchangeState>PendingState::reject(const ExchangeContext&c,std::int64_t a)const{if(a!=c.receiverId)throw ForbiddenException("Only the receiver can reject","RECEIVER_ONLY");return std::make_unique<RejectedState>();}
std::unique_ptr<IExchangeState>PendingState::cancel(const ExchangeContext&c,std::int64_t a)const{if(a!=c.senderId)throw ForbiddenException("Only the sender can cancel a pending request","SENDER_ONLY");return std::make_unique<CancelledState>();}
std::unique_ptr<IExchangeState>PendingState::complete(const ExchangeContext&,std::int64_t)const{invalid(name(),"complete");return{};}
std::unique_ptr<IExchangeState>AcceptedState::accept(const ExchangeContext&,std::int64_t)const{invalid(name(),"accept");return{};}
std::unique_ptr<IExchangeState>AcceptedState::reject(const ExchangeContext&,std::int64_t)const{invalid(name(),"reject");return{};}
std::unique_ptr<IExchangeState>AcceptedState::cancel(const ExchangeContext&c,std::int64_t a)const{participant(c,a);return std::make_unique<CancelledState>();}
std::unique_ptr<IExchangeState>AcceptedState::complete(const ExchangeContext&c,std::int64_t a)const{participant(c,a);if(!c.hasCompletedSession)throw InvalidTransitionException("A completed learning session is required","SESSION_REQUIRED");return std::make_unique<CompletedState>();}
#define TERMINAL(Name) std::unique_ptr<IExchangeState>Name::accept(const ExchangeContext&,std::int64_t)const{invalid(name(),"accept");return{};}std::unique_ptr<IExchangeState>Name::reject(const ExchangeContext&,std::int64_t)const{invalid(name(),"reject");return{};}std::unique_ptr<IExchangeState>Name::cancel(const ExchangeContext&,std::int64_t)const{invalid(name(),"cancel");return{};}std::unique_ptr<IExchangeState>Name::complete(const ExchangeContext&,std::int64_t)const{invalid(name(),"complete");return{};}
TERMINAL(RejectedState) TERMINAL(CancelledState) TERMINAL(CompletedState)
#undef TERMINAL
std::vector<std::string>PendingState::allowedActions(const ExchangeContext&c,std::int64_t a)const{if(a==c.receiverId)return {"accept","reject"};if(a==c.senderId)return {"cancel"};return {};}
std::vector<std::string>AcceptedState::allowedActions(const ExchangeContext&c,std::int64_t a)const{if(a!=c.senderId&&a!=c.receiverId)return {};std::vector<std::string>actions{"cancel"};if(c.hasCompletedSession)actions.push_back("complete");return actions;}
std::vector<std::string>RejectedState::allowedActions(const ExchangeContext&,std::int64_t)const{return {};}
std::vector<std::string>CancelledState::allowedActions(const ExchangeContext&,std::int64_t)const{return {};}
std::vector<std::string>CompletedState::allowedActions(const ExchangeContext&,std::int64_t)const{return {};}
}
