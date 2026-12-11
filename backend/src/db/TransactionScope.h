#pragma once
#include "DbSessionProvider.h"
#include <memory>
#include <mutex>
namespace skillbridge {
class TransactionScope {
 public:
  explicit TransactionScope(std::shared_ptr<DbSessionProvider> db);
  ~TransactionScope();
  TransactionScope(const TransactionScope&)=delete;
  TransactionScope& operator=(const TransactionScope&)=delete;
  void commit();
 private:
  std::shared_ptr<DbSessionProvider> db_;
  std::unique_lock<std::recursive_mutex> lock_;
  bool active_{true};
};
}
