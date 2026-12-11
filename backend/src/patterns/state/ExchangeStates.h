#pragma once
#include "IExchangeState.h"
namespace skillbridge {
#define EXCHANGE_STATE(Name,Label,Accepted,Completed) class Name final:public IExchangeState{public:std::unique_ptr<IExchangeState>accept(const ExchangeContext&,std::int64_t)const override;std::unique_ptr<IExchangeState>reject(const ExchangeContext&,std::int64_t)const override;std::unique_ptr<IExchangeState>cancel(const ExchangeContext&,std::int64_t)const override;std::unique_ptr<IExchangeState>complete(const ExchangeContext&,std::int64_t)const override;std::vector<std::string>allowedActions(const ExchangeContext&,std::int64_t)const override;const char*name()const noexcept override{return Label;}bool isAccepted()const noexcept override{return Accepted;}bool isCompleted()const noexcept override{return Completed;}};
EXCHANGE_STATE(PendingState,"Pending",false,false)
EXCHANGE_STATE(AcceptedState,"Accepted",true,false)
EXCHANGE_STATE(RejectedState,"Rejected",false,false)
EXCHANGE_STATE(CancelledState,"Cancelled",false,false)
EXCHANGE_STATE(CompletedState,"Completed",false,true)
#undef EXCHANGE_STATE
}
