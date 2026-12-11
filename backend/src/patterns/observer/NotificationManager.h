#pragma once
#include "ISubject.h"
#include "IObserver.h"
#include <mutex>
#include <vector>
namespace skillbridge {
class NotificationManager final:public ISubject {
 public:
 void attach(std::shared_ptr<IObserver>)override;
 void detach(const IObserver*)override;
 void notify(const DomainEvent&)override;
 private:
 std::mutex mutex_;
 std::vector<std::shared_ptr<IObserver>> observers_;
};
}
