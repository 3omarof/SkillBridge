#include "../src/db/DbSessionProvider.h"
#include "../src/models/DomainEvent.h"
#include "../src/patterns/observer/NotificationManager.h"
#include "../src/patterns/observer/IObserver.h"
#include "../src/repositories/ExchangeRequestRepository.h"
#include "../src/repositories/ReviewRepository.h"
#include "../src/services/ReviewService.h"
#include "../src/utils/Errors.h"
#include <gtest/gtest.h>
#include <sqlite3.h>
#include <filesystem>
#include <stdexcept>
using namespace skillbridge;
namespace{struct Recorder final:IObserver{void onEvent(const DomainEvent&)override{}};}
TEST(ReviewService,RequiresCompletedParticipantAndRejectsDuplicate){auto path=std::filesystem::temp_directory_path()/"skillbridge-review-service.sqlite";std::error_code ec;std::filesystem::remove(path,ec);auto db=std::make_shared<DbSessionProvider>(path.string());const char*schema="CREATE TABLE exchange_requests(id INTEGER PRIMARY KEY,sender_id INTEGER,receiver_id INTEGER,message TEXT,status TEXT,created_at TEXT,updated_at TEXT);CREATE TABLE reviews(id INTEGER PRIMARY KEY,exchange_request_id INTEGER,reviewer_id INTEGER,reviewee_id INTEGER,rating INTEGER,comment TEXT,created_at TEXT,updated_at TEXT,UNIQUE(exchange_request_id,reviewer_id));INSERT INTO exchange_requests VALUES(1,1,2,'','Accepted','','');";ASSERT_EQ(sqlite3_exec(db->connection(),schema,nullptr,nullptr,nullptr),SQLITE_OK);auto requests=std::make_shared<ExchangeRequestRepository>(db);auto reviews=std::make_shared<ReviewRepository>(db);auto manager=std::make_shared<NotificationManager>();manager->attach(std::make_shared<Recorder>());ReviewService service(db,requests,reviews,manager);
EXPECT_THROW(service.create(1,1,5,"too early"),ConflictException);
EXPECT_THROW(service.create(3,1,5,"stranger"),NotFoundException);sqlite3_exec(db->connection(),"UPDATE exchange_requests SET status='Completed' WHERE id=1",nullptr,nullptr,nullptr);auto first=service.create(1,1,5,"good partner");EXPECT_EQ(first.revieweeId,2);EXPECT_NE(first.reviewerId,first.revieweeId);
EXPECT_THROW(service.create(1,1,4,"duplicate"),ConflictException);auto second=service.create(2,1,4,"good exchange");EXPECT_EQ(second.revieweeId,1);manager.reset();requests.reset();reviews.reset();db.reset();std::filesystem::remove(path,ec);}
