#pragma once
#include "../../models/DomainEvent.h"
#include <memory>
namespace skillbridge {
class IObserver;
class ISubject {
 public:
 virtual ~ISubject()=default;
 virtual void attach(std::shared_ptr<IObserver>)=0;
 virtual void detach(const IObserver*)=0;
 virtual void notify(const DomainEvent&)=0;
};
}
