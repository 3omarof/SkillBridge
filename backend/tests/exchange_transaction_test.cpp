#include "../src/db/DbSessionProvider.h"
#include "../src/models/DomainEvent.h"
#include "../src/patterns/observer/NotificationManager.h"
#include "../src/patterns/observer/IObserver.h"
#include "../src/patterns/observer/UserNotificationObserver.h"
#include "../src/patterns/factory/NotificationCreators.h"
#include "../src/patterns/factory/NotificationCreatorRegistry.h"
#include "../src/repositories/ExchangeRequestRepository.h"
#include "../src/repositories/INotificationRepository.h"
#include "../src/repositories/SessionRepository.h"
#include "../src/services/ExchangeRequestService.h"
#include <gtest/gtest.h>
#include <sqlite3.h>
#include <filesystem>
#include <stdexcept>
using namespace skillbridge;
namespace {struct FailingRepository final:INotificationRepository{void save(Notification&)override{throw std::runtime_error("simulated notification persistence failure");}std::vector<Notification>listForUser(std::int64_t,int,int)const override{return{};}std::int64_t unreadCount(std::int64_t)const override{return 0;}std::int64_t countForUser(std::int64_t)const override{return 0;}bool markRead(std::int64_t,std::int64_t)override{return false;}std::int64_t markAllRead(std::int64_t)override{return 0;}};}
TEST(ExchangeTransaction,NotificationFailureRollsBackRequestStatus){auto path=std::filesystem::temp_directory_path()/"skillbridge-phase3-rollback.sqlite";std::error_code ignored;std::filesystem::remove(path,ignored);auto db=std::make_shared<DbSessionProvider>(path.string());const char*schema="CREATE TABLE users(id INTEGER PRIMARY KEY,full_name TEXT,email TEXT,password_hash TEXT,role TEXT,status TEXT,bio TEXT,location TEXT,experience_level TEXT,profile_picture_path TEXT);CREATE TABLE exchange_requests(id INTEGER PRIMARY KEY,sender_id INTEGER,receiver_id INTEGER,message TEXT,status TEXT,created_at TEXT,updated_at TEXT);CREATE TABLE learning_sessions(id INTEGER PRIMARY KEY,exchange_request_id INTEGER,status TEXT);INSERT INTO users VALUES(1,'Sender','s@test','x','user','active','','','Beginner','');INSERT INTO users VALUES(2,'Receiver','r@test','x','user','active','','','Beginner','');INSERT INTO exchange_requests VALUES(1,1,2,'hello','Pending','','');";char*err=nullptr;ASSERT_EQ(sqlite3_exec(db->connection(),schema,nullptr,nullptr,&err),SQLITE_OK)<< (err?err:"");sqlite3_free(err);auto requests=std::make_shared<ExchangeRequestRepository>(db);auto users=std::make_shared<UserRepository>(db);auto sessions=std::make_shared<SessionRepository>(db);auto notifications=std::make_shared<NotificationManager>();auto registry=std::make_shared<NotificationCreatorRegistry>();registry->registerCreator(EventType::RequestAccepted,std::make_shared<RequestAcceptedNotificationCreator>());notifications->attach(std::make_shared<UserNotificationObserver>(std::make_shared<FailingRepository>(),registry));ExchangeRequestService service(db,users,requests,sessions,notifications);
EXPECT_THROW(service.transition(1,2,"accept"),std::runtime_error);EXPECT_STREQ(requests->find(1).statusName(),"Pending");notifications.reset();requests.reset();sessions.reset();users.reset();db.reset();std::filesystem::remove(path,ignored);}
