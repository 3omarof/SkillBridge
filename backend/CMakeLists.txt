cmake_minimum_required(VERSION 3.20)
project(SkillBridge VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(SKILLBRIDGE_BUILD_TESTS "Build SkillBridge unit tests" ON)

find_package(Drogon CONFIG REQUIRED)
find_package(SQLite3 REQUIRED)
if(NOT TARGET SQLite::SQLite3)
  add_library(SQLite::SQLite3 UNKNOWN IMPORTED GLOBAL)
  if(SQLite3_LIBRARY)
    set(_skillbridge_sqlite_library "${SQLite3_LIBRARY}")
  else()
    set(_skillbridge_sqlite_library "${SQLITE3_LIBRARIES}")
  endif()
  if(SQLite3_INCLUDE_DIRS)
    set(_skillbridge_sqlite_include "${SQLite3_INCLUDE_DIRS}")
  else()
    set(_skillbridge_sqlite_include "${SQLITE3_INCLUDE_DIRS}")
  endif()
  set_target_properties(SQLite::SQLite3 PROPERTIES
    IMPORTED_LOCATION "${_skillbridge_sqlite_library}"
    INTERFACE_INCLUDE_DIRECTORIES "${_skillbridge_sqlite_include}")
endif()
find_package(PkgConfig REQUIRED)
pkg_check_modules(SODIUM REQUIRED IMPORTED_TARGET libsodium)

include(FetchContent)
FetchContent_Declare(jwt-cpp
  GIT_REPOSITORY https://github.com/Thalhammer/jwt-cpp.git
  GIT_TAG v0.7.1
  GIT_SHALLOW TRUE)
set(JWT_BUILD_EXAMPLES OFF CACHE BOOL "Disable jwt-cpp examples in the application build" FORCE)
FetchContent_MakeAvailable(jwt-cpp)

add_library(skillbridge_core STATIC
  src/db/DbSessionProvider.cpp
  src/db/TransactionScope.cpp
  src/repositories/UserRepository.cpp
  src/repositories/SeedRepository.cpp
  src/repositories/SkillRepository.cpp
  src/repositories/NotificationRepository.cpp
  src/repositories/ExchangeRequestRepository.cpp
  src/repositories/SessionRepository.cpp
  src/repositories/ReviewRepository.cpp
  src/repositories/ReportRepository.cpp
  src/services/AuthService.cpp
  src/services/Seeder.cpp
  src/services/SkillService.cpp
  src/services/UserService.cpp
  src/services/AdminService.cpp
  src/services/NotificationService.cpp
  src/services/ExchangeRequestService.cpp
  src/services/MatchingService.cpp
  src/services/ReviewService.cpp
  src/services/ReportService.cpp
  src/services/SessionService.cpp
  src/utils/PasswordHasher.cpp
  src/utils/JwtService.cpp
  src/utils/ErrorMapper.cpp
  src/middleware/AuthFilter.cpp
  src/middleware/AdminFilter.cpp
  src/patterns/observer/NotificationManager.cpp
  src/patterns/observer/UserNotificationObserver.cpp
  src/patterns/factory/NotificationCreators.cpp
  src/patterns/factory/NotificationCreatorRegistry.cpp
  src/controllers/NotificationController.cpp
  src/controllers/ExchangeRequestController.cpp
  src/controllers/MatchingController.cpp
  src/controllers/ReviewController.cpp
  src/controllers/ReportController.cpp
  src/controllers/SessionController.cpp
  src/models/ExchangeRequest.cpp
  src/patterns/state/ExchangeStates.cpp
  src/patterns/state/ExchangeStateFactory.cpp
  src/patterns/strategy/MatchingStrategies.cpp
  src/patterns/strategy/StrategyRegistry.cpp)
target_include_directories(skillbridge_core PUBLIC src)
target_link_libraries(skillbridge_core PUBLIC SQLite::SQLite3 PkgConfig::SODIUM jwt-cpp::jwt-cpp Drogon::Drogon)
target_compile_options(skillbridge_core PRIVATE -Wall -Wextra)

add_executable(skillbridge_server src/main.cpp)
target_link_libraries(skillbridge_server PRIVATE skillbridge_core Drogon::Drogon)
target_compile_options(skillbridge_server PRIVATE -Wall -Wextra)

if(SKILLBRIDGE_BUILD_TESTS)
  enable_testing()
  FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
    GIT_SHALLOW TRUE)
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)
  include(GoogleTest)
  add_executable(skillbridge_tests tests/test_main.cpp tests/notification_patterns_test.cpp tests/exchange_state_test.cpp tests/exchange_transaction_test.cpp tests/session_status_test.cpp tests/session_service_test.cpp tests/review_service_test.cpp tests/matching_strategy_test.cpp)
  target_link_libraries(skillbridge_tests PRIVATE skillbridge_core GTest::gtest_main)
  target_compile_options(skillbridge_tests PRIVATE -Wall -Wextra)
  gtest_discover_tests(skillbridge_tests)
endif()
