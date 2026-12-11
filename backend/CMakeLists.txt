cmake_minimum_required(VERSION 3.20)
project(SkillBridge VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(SKILLBRIDGE_BUILD_TESTS "Build SkillBridge unit tests" ON)

find_package(Drogon CONFIG REQUIRED)
find_package(SQLite3 REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SODIUM REQUIRED IMPORTED_TARGET libsodium)

include(FetchContent)
FetchContent_Declare(jwt-cpp
  GIT_REPOSITORY https://github.com/Thalhammer/jwt-cpp.git
  GIT_TAG v0.7.1
  GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(jwt-cpp)

add_library(skillbridge_core STATIC
  src/db/DbSessionProvider.cpp
  src/db/TransactionScope.cpp
  src/repositories/UserRepository.cpp
  src/repositories/SeedRepository.cpp
  src/repositories/SkillRepository.cpp
  src/services/AuthService.cpp
  src/services/Seeder.cpp
  src/services/SkillService.cpp
  src/services/UserService.cpp
  src/services/AdminService.cpp
  src/utils/PasswordHasher.cpp
  src/utils/JwtService.cpp
  src/utils/ErrorMapper.cpp
  src/middleware/AuthFilter.cpp
  src/middleware/AdminFilter.cpp)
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
  add_executable(skillbridge_tests tests/test_main.cpp)
  target_link_libraries(skillbridge_tests PRIVATE skillbridge_core GTest::gtest_main)
  target_compile_options(skillbridge_tests PRIVATE -Wall -Wextra)
  gtest_discover_tests(skillbridge_tests)
endif()
