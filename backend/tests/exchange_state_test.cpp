#include "../src/models/ExchangeRequest.h"
#include "../src/patterns/state/ExchangeStateFactory.h"
#include "../src/utils/Errors.h"
#include <gtest/gtest.h>
using namespace skillbridge;
namespace { ExchangeContext context{10,20,true}; ExchangeRequest request(const char*s){return ExchangeRequest(1,10,20,"",ExchangeStateFactory::fromString(s));} }
TEST(ExchangeState,ValidTransitions){auto p=request("Pending");p.accept(context,20);EXPECT_STREQ(p.statusName(),"Accepted");auto q=request("Pending");q.reject(context,20);EXPECT_STREQ(q.statusName(),"Rejected");auto r=request("Pending");r.cancel(context,10);EXPECT_STREQ(r.statusName(),"Cancelled");auto a=request("Accepted");a.cancel(context,20);EXPECT_STREQ(a.statusName(),"Cancelled");auto b=request("Accepted");b.complete(context,10);EXPECT_STREQ(b.statusName(),"Completed");}
TEST(ExchangeState,InvalidTransitionsConflict){auto pending=request("Pending");
EXPECT_THROW(pending.complete(context,10),InvalidTransitionException);for(const char*s:{"Accepted","Rejected","Cancelled","Completed"}){auto r=request(s);
EXPECT_THROW(r.accept(context,20),InvalidTransitionException);}for(const char*s:{"Rejected","Cancelled","Completed"}){auto r=request(s);
EXPECT_THROW(r.reject(context,20),InvalidTransitionException);
EXPECT_THROW(r.cancel(context,20),InvalidTransitionException);
EXPECT_THROW(r.complete(context,20),InvalidTransitionException);}auto r=request("Accepted");
EXPECT_THROW(r.reject(context,20),InvalidTransitionException);
EXPECT_THROW(r.complete(ExchangeContext{10,20,false},10),InvalidTransitionException);}
TEST(ExchangeState,ActorRulesAreEnforcedInsideStates){auto p=request("Pending");
EXPECT_THROW(p.accept(context,10),ForbiddenException);
EXPECT_THROW(p.reject(context,10),ForbiddenException);
EXPECT_THROW(p.cancel(context,20),ForbiddenException);auto a=request("Accepted");
EXPECT_NO_THROW(a.cancel(context,10));auto b=request("Accepted");
EXPECT_NO_THROW(b.complete(context,20));auto c=request("Accepted");
EXPECT_THROW(c.complete(context,99),ForbiddenException);}
TEST(ExchangeState,FactoryMapsAllValuesAndRejectsUnknown){for(const char*s:{"Pending","Accepted","Rejected","Cancelled","Completed"})EXPECT_STREQ(ExchangeStateFactory::fromString(s)->name(),s);
EXPECT_THROW(ExchangeStateFactory::fromString("Unknown"),std::invalid_argument);}
