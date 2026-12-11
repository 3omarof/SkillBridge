#include "../src/patterns/factory/NotificationCreatorRegistry.h"
#include "../src/patterns/factory/NotificationCreators.h"
#include "../src/patterns/observer/NotificationManager.h"
#include "../src/patterns/observer/IObserver.h"
#include <gtest/gtest.h>
#include <typeindex>
using namespace skillbridge;
namespace {
struct Case{std::string event;std::shared_ptr<NotificationCreator>creator;std::type_index model;const char*title;const char*message;};
std::vector<Case>cases(){return{
{EventType::RequestCreated,std::make_shared<ExchangeRequestNotificationCreator>(),std::type_index(typeid(ExchangeRequestNotification)),"New exchange request","You received a new skill exchange request."},
{EventType::RequestAccepted,std::make_shared<RequestAcceptedNotificationCreator>(),std::type_index(typeid(RequestAcceptedNotification)),"Exchange request accepted","Your skill exchange request was accepted."},
{EventType::RequestRejected,std::make_shared<RequestRejectedNotificationCreator>(),std::type_index(typeid(RequestRejectedNotification)),"Exchange request declined","Your skill exchange request was declined."},
{EventType::RequestCancelled,std::make_shared<RequestCancelledNotificationCreator>(),std::type_index(typeid(RequestCancelledNotification)),"Exchange request cancelled","A skill exchange request was cancelled."},
{EventType::RequestCompleted,std::make_shared<RequestCompletedNotificationCreator>(),std::type_index(typeid(RequestCompletedNotification)),"Exchange completed","Your skill exchange was marked completed."},
{EventType::SessionScheduled,std::make_shared<SessionScheduledNotificationCreator>(),std::type_index(typeid(SessionScheduledNotification)),"Learning session scheduled","A learning session was scheduled."},
{EventType::SessionUpdated,std::make_shared<SessionUpdatedNotificationCreator>(),std::type_index(typeid(SessionUpdatedNotification)),"Learning session updated","A learning session was updated."},
{EventType::SessionCancelled,std::make_shared<SessionCancelledNotificationCreator>(),std::type_index(typeid(SessionCancelledNotification)),"Learning session cancelled","A learning session was cancelled."},
{EventType::ReviewReceived,std::make_shared<ReviewReceivedNotificationCreator>(),std::type_index(typeid(ReviewReceivedNotification)),"New review received","You received a review from your exchange partner."}};}
struct FakeObserver final:IObserver{int calls{};std::vector<DomainEvent>events;void onEvent(const DomainEvent&e)override{++calls;events.push_back(e);}};
}
TEST(NotificationFactory,EveryCreatorCreatesCorrectSubclassAndContent){for(const auto&c:cases()){DomainEvent e{c.event,1,22,33,{}};auto n=c.creator->createNotification(e);EXPECT_EQ(std::type_index(typeid(*n)),c.model);EXPECT_EQ(n->type,c.event);EXPECT_EQ(n->userId,22);EXPECT_EQ(n->title,c.title);EXPECT_EQ(n->message,c.message);EXPECT_EQ(n->relatedEntityId,33);}}
TEST(NotificationFactory,RegistryMapsAllNineAndRejectsUnknown){NotificationCreatorRegistry r;for(const auto&c:cases())r.registerCreator(c.event,c.creator);
EXPECT_NO_THROW(r.validateComplete());for(const auto&c:cases()){DomainEvent e{c.event,1,2,3,{}};auto n=r.create(e);EXPECT_EQ(std::type_index(typeid(*n)),c.model);EXPECT_EQ(n->userId,2);}
EXPECT_THROW(r.create(DomainEvent{"SomethingElse",0,0,0,{}}),std::invalid_argument);NotificationCreatorRegistry incomplete;
EXPECT_THROW(incomplete.validateComplete(),std::runtime_error);}
TEST(NotificationObserver,ManagerDeliversOnlyToAttachedObservers){NotificationManager s;auto a=std::make_shared<FakeObserver>(),b=std::make_shared<FakeObserver>();s.attach(a);s.attach(b);DomainEvent e{EventType::RequestCreated,1,2,3,{}};s.notify(e);EXPECT_EQ(a->calls,1);EXPECT_EQ(b->calls,1);s.detach(b.get());s.notify(e);EXPECT_EQ(a->calls,2);EXPECT_EQ(b->calls,1);EXPECT_EQ(a->events.back().type,EventType::RequestCreated);}
