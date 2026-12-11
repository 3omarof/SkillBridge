#pragma once
#include <sqlite3.h>
#include <mutex>
#include <string>
namespace skillbridge {
class DbSessionProvider {
 public:
  explicit DbSessionProvider(const std::string& path);
  ~DbSessionProvider();
  DbSessionProvider(const DbSessionProvider&)=delete;
  DbSessionProvider& operator=(const DbSessionProvider&)=delete;
  sqlite3* connection() const noexcept { return db_; }
  std::recursive_mutex& mutex() noexcept { return mutex_; }
  void initialize(const std::string& schemaPath);
 private: sqlite3* db_{nullptr}; std::recursive_mutex mutex_;
};
}
