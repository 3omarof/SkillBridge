#include "ExchangeStateFactory.h"
#include "ExchangeStates.h"
#include <stdexcept>
namespace skillbridge {
std::unique_ptr<IExchangeState>ExchangeStateFactory::fromString(const std::string&s){if(s=="Pending")return std::make_unique<PendingState>();if(s=="Accepted")return std::make_unique<AcceptedState>();if(s=="Rejected")return std::make_unique<RejectedState>();if(s=="Cancelled")return std::make_unique<CancelledState>();if(s=="Completed")return std::make_unique<CompletedState>();throw std::invalid_argument("Unknown exchange request status: "+s);}
}
