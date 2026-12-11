#include "../src/db/DbSessionProvider.h"
#include "../src/models/DomainEvent.h"
#include "../src/patterns/observer/NotificationManager.h"
#include "../src/patterns/observer/IObserver.h"
#include "../src/repositories/ExchangeRequestRepository.h"
#include "../src/repositories/SessionRepository.h"
#include "../src/services/SessionService.h"
#include "../src/utils/Errors.h"
#include <gtest/gtest.h>
#include <sqlite3.h>
#include <filesystem>
#include <stdexcept>
using namespace skillbridge;
namespace{struct Recorder final:IObserver{void onEvent(const DomainEvent&)override{}};std::shared_ptr<DbSessionProvider> sessionDb(const std::filesystem::path&p,const char*status){auto db=std::make_shared<DbSessionProvider>(p.string());std::string sql="CREATE TABLE exchange_requests(id INTEGER PRIMARY KEY,sender_id INTEGER,receiver_id INTEGER,message TEXT,status TEXT,created_at TEXT,updated_at TEXT);CREATE TABLE learning_sessions(id INTEGER PRIMARY KEY,exchange_request_id INTEGER,skill_id INTEGER,teacher_id INTEGER,learner_id INTEGER,scheduled_at TEXT,duration_minutes INTEGER,details TEXT,status TEXT,created_at TEXT,updated_at TEXT);CREATE TABLE user_offered_skills(user_id INTEGER,skill_id INTEGER);INSERT INTO exchange_requests VALUES(1,1,2,'','"+std::string(status)+"','','');INSERT INTO user_offered_skills VALUES(1,7);";if(sqlite3_exec(db->connection(),sql.c_str(),nullptr,nullptr,nullptr)!=SQLITE_OK)throw std::runtime_error("Could not initialize test database");return db;}}
TEST(SessionService,RejectsCreationForNonAcceptedExchangeAndNonParticipant){auto path=std::filesystem::temp_directory_path()/"skillbridge-session-guard.sqlite";std::error_code ec;std::filesystem::remove(path,ec);auto db=sessionDb(path,"Pending");auto requests=std::make_shared<ExchangeRequestRepository>(db);auto sessions=std::make_shared<SessionRepository>(db);auto manager=std::make_shared<NotificationManager>();manager->attach(std::make_shared<Recorder>());SessionService service(db,requests,sessions,manager);LearningSession input;input.exchangeRequestId=1;input.skillId=7;input.teacherId=1;input.learnerId=2;input.scheduledAt="2099-12-31T12:00:00Z";input.durationMinutes=60;
EXPECT_THROW(service.create(1,input),ConflictException);sqlite3_exec(db->connection(),"UPDATE exchange_requests SET status='Accepted' WHERE id=1",nullptr,nullptr,nullptr);
EXPECT_THROW(service.create(3,input),NotFoundException);manager.reset();requests.reset();sessions.reset();db.reset();std::filesystem::remove(path,ec);}
