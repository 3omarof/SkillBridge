#pragma once
#include "../db/DbSessionProvider.h"
#include "../models/ExchangeRequest.h"
#include <memory>
#include <vector>
namespace skillbridge {
class ExchangeRequestRepository {
 public:
  explicit ExchangeRequestRepository(std::shared_ptr<DbSessionProvider> db):db_(std::move(db)){}
  ExchangeRequest create(std::int64_t sender,std::int64_t receiver,const std::string& message) const;
  ExchangeRequest find(std::int64_t id) const;
  std::vector<ExchangeRequest> list(std::int64_t userId,bool incoming) const;
  std::vector<ExchangeRequest> listAdmin(const std::string& status) const;
  void save(const ExchangeRequest& request) const;
  bool activeBetween(std::int64_t first,std::int64_t second) const;
 private: std::shared_ptr<DbSessionProvider> db_;
};
}
