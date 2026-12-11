#include "NotificationCreatorRegistry.h"
#include <drogon/drogon.h>
#include <stdexcept>
namespace skillbridge {
const std::vector<std::string>&NotificationCreatorRegistry::eventTypes(){static const std::vector<std::string>v={EventType::RequestCreated,EventType::RequestAccepted,EventType::RequestRejected,EventType::RequestCancelled,EventType::RequestCompleted,EventType::SessionScheduled,EventType::SessionUpdated,EventType::SessionCancelled,EventType::ReviewReceived};return v;}
void NotificationCreatorRegistry::registerCreator(const std::string&t,std::shared_ptr<NotificationCreator>c){if(!c)throw std::invalid_argument("Notification creator cannot be null");if(!creators_.emplace(t,std::move(c)).second)throw std::logic_error("Duplicate notification creator: "+t);}
void NotificationCreatorRegistry::validateComplete()const{for(const auto&t:eventTypes())if(creators_.find(t)==creators_.end())throw std::runtime_error("Missing notification creator: "+t);}
std::unique_ptr<Notification>NotificationCreatorRegistry::create(const DomainEvent&e)const{auto it=creators_.find(e.type);if(it==creators_.end())throw std::invalid_argument("Unknown notification event type: "+e.type);LOG_DEBUG<<"Factory selected creator for event="<<e.type;return it->second->createNotification(e);}
}
