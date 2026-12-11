#include "NotificationManager.h"
#include <algorithm>
#include <drogon/drogon.h>
namespace skillbridge {
void NotificationManager::attach(std::shared_ptr<IObserver> o){if(!o)return;std::lock_guard<std::mutex>l(mutex_);if(std::none_of(observers_.begin(),observers_.end(),[&](const auto&x){return x.get()==o.get();}))observers_.push_back(std::move(o));}
void NotificationManager::detach(const IObserver*o){std::lock_guard<std::mutex>l(mutex_);observers_.erase(std::remove_if(observers_.begin(),observers_.end(),[&](const auto&x){return x.get()==o;}),observers_.end());}
void NotificationManager::notify(const DomainEvent&e){std::vector<std::shared_ptr<IObserver>> copy;{std::lock_guard<std::mutex>l(mutex_);copy=observers_;}LOG_DEBUG<<"Observer notify event="<<e.type<<" actor="<<e.actorId<<" recipient="<<e.recipientId;for(const auto&o:copy)o->onEvent(e);}
}
