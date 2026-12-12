#include "../src/utils/PasswordHasher.h"
#include "../src/utils/JwtService.h"
#include "../src/utils/ErrorMapper.h"
#include <gtest/gtest.h>
#include <jwt-cpp/jwt.h>
#include <chrono>
#include <sodium.h>
using namespace skillbridge;
namespace { const char* kTestSecret = "0123456789abcdef0123456789abcdef"; }
TEST(PasswordHasher, Argon2idRoundTripAndUniqueSalts){ASSERT_GE(sodium_init(),0);auto a=PasswordHasher::hash("strong test password"),b=PasswordHasher::hash("strong test password");EXPECT_NE(a,b);EXPECT_TRUE(PasswordHasher::verify(a,"strong test password"));EXPECT_FALSE(PasswordHasher::verify(a,"wrong"));}
TEST(JwtService, RejectsMissingOrShortSecret){
 EXPECT_THROW(JwtService(""),std::invalid_argument);
 EXPECT_THROW(JwtService("short-secret"),std::invalid_argument);
}
TEST(JwtService, ValidTokenRoundTrip){JwtService s(kTestSecret);EXPECT_EQ(s.verify(s.issue(42)),42);}
TEST(JwtService, RejectsExpiredToken){JwtService s(kTestSecret);using namespace std::chrono;auto t=jwt::create().set_subject("42").set_expires_at(system_clock::now()-hours(1)).sign(jwt::algorithm::hs256{kTestSecret});
EXPECT_THROW(s.verify(t),std::invalid_argument);}
TEST(JwtService, RejectsTamperingAndWrongSecret){
 JwtService s(kTestSecret);auto t=s.issue(42);auto sig=t.rfind('.');t[sig+1]=t[sig+1]=='a'?'b':'a';

EXPECT_THROW(s.verify(t),std::invalid_argument);
 auto wrong=jwt::create().set_subject("42").set_expires_at(std::chrono::system_clock::now()+std::chrono::hours(1)).sign(jwt::algorithm::hs256{"fedcba9876543210fedcba9876543210"});

EXPECT_THROW(s.verify(wrong),std::invalid_argument);
}
TEST(ErrorMapper, MapsTypesAndReturnsOneJsonShape){ValidationException a("bad","BAD_INPUT");EXPECT_EQ(ErrorMapper::map(a).status,400);UnauthorizedException b("no","INVALID_CREDENTIALS");EXPECT_EQ(ErrorMapper::map(b).code,"INVALID_CREDENTIALS");EXPECT_EQ(ErrorMapper::map(b).status,401);ForbiddenException c("no","ACCOUNT_SUSPENDED");EXPECT_EQ(ErrorMapper::map(c).status,403);NotFoundException d;EXPECT_EQ(ErrorMapper::map(d).status,404);ConflictException e("taken","EMAIL_TAKEN");EXPECT_EQ(ErrorMapper::map(e).status,409);auto body=ErrorMapper::body(e);EXPECT_EQ(body["error"]["code"].asString(),"EMAIL_TAKEN");EXPECT_EQ(body["error"]["message"].asString(),"taken");std::runtime_error x("secret database detail");auto m=ErrorMapper::map(x);EXPECT_EQ(m.status,500);EXPECT_EQ(m.code,"INTERNAL_ERROR");EXPECT_EQ(m.message,"Unexpected server error");auto unknown=ErrorMapper::body(x);EXPECT_EQ(unknown["error"]["message"].asString(),"Unexpected server error");}
