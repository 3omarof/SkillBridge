#pragma once
#include "../../models/DomainEvent.h"
namespace skillbridge {
class IObserver {
 public:
 virtual ~IObserver()=default;
 virtual void onEvent(const DomainEvent&)=0;
};
}
