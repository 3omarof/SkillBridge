#pragma once
#include "NotificationCreator.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
namespace skillbridge {
class NotificationCreatorRegistry {
 public:
 void registerCreator(const std::string&,std::shared_ptr<NotificationCreator>);
 void validateComplete()const;
 std::unique_ptr<Notification> create(const DomainEvent&)const;
 static const std::vector<std::string>& eventTypes();
 private:std::unordered_map<std::string,std::shared_ptr<NotificationCreator>> creators_;
};
}
