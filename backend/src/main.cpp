#include "db/DbSessionProvider.h"
#include "repositories/UserRepository.h"
#include "services/AuthService.h"
#include "services/Seeder.h"
#include "services/SkillService.h"
#include "services/UserService.h"
#include "services/AdminService.h"
#include "repositories/NotificationRepository.h"
#include "services/NotificationService.h"
#include "controllers/NotificationController.h"
#include "controllers/ExchangeRequestController.h"
#include "repositories/ExchangeRequestRepository.h"
#include "repositories/SessionRepository.h"
#include "services/ExchangeRequestService.h"
#include "services/SessionService.h"
#include "controllers/SessionController.h"
#include "controllers/MatchingController.h"
#include "controllers/ReviewController.h"
#include "repositories/ReviewRepository.h"
#include "services/ReviewService.h"
#include "controllers/ReportController.h"
#include "services/ReportService.h"
#include "repositories/ReportRepository.h"
#include <cmath>
#include "patterns/strategy/MatchingStrategies.h"
#include "patterns/observer/NotificationManager.h"
#include "patterns/observer/UserNotificationObserver.h"
#include "patterns/factory/NotificationCreators.h"
#include "patterns/factory/NotificationCreatorRegistry.h"

#include "utils/ErrorMapper.h"
#include "middleware/AuthFilter.h"
#include "middleware/AdminFilter.h"
#include <drogon/drogon.h>
#include <sodium.h>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <string>
#include <string_view>
#include <system_error>
using namespace drogon;
using namespace skillbridge;
namespace {
Json::Value config(){
 std::ifstream f("backend/config.json");if(!f)throw std::runtime_error("Cannot open backend/config.json");
 Json::CharReaderBuilder b;Json::Value v;std::string e;if(!Json::parseFromStream(b,f,&v,&e))throw std::runtime_error("Invalid config.json: "+e);return v;
}
Json::Value authJson(const AuthResult&r){Json::Value j;j["token"]=r.token;j["user"]["id"]=Json::Int64(r.user.id);j["user"]["full_name"]=r.user.fullName;j["user"]["email"]=r.user.email;j["user"]["role"]=r.user.role;return j;}
Json::Value userJson(const User&u){Json::Value j;j["id"]=Json::Int64(u.id);j["full_name"]=u.fullName;j["email"]=u.email;j["role"]=u.role;j["bio"]=u.bio;j["location"]=u.location;j["experience_level"]=u.experienceLevel;j["profile_picture_path"]=u.profilePicturePath;return j;}
HttpResponsePtr fail(int s,const std::string&c,const std::string&m){Json::Value j;j["error"]["code"]=c;j["error"]["message"]=m;auto r=HttpResponse::newHttpJsonResponse(j);r->setStatusCode(static_cast<HttpStatusCode>(s));return r;}
HttpResponsePtr mapped(const std::exception&e){auto m=ErrorMapper::map(e);if(m.status==500)LOG_ERROR<<e.what();auto r=HttpResponse::newHttpJsonResponse(ErrorMapper::body(e));r->setStatusCode(static_cast<HttpStatusCode>(m.status));return r;}
std::string field(const Json::Value&j,const char*k){return j.isMember(k)&&j[k].isString()?j[k].asString():"";}
std::int64_t parseId(const std::string&s,const std::string&name){try{std::size_t n=0;auto v=std::stoll(s,&n);if(n!=s.size()||v<=0)throw std::invalid_argument("bad");return v;}catch(...){throw ValidationException(name+" must be a positive integer");}}
std::int64_t idField(const Json::Value&j,const char*k){if(!j.isMember(k))throw ValidationException(std::string(k)+" is required");if(j[k].isIntegral()){auto v=j[k].asInt64();if(v>0)return v;}if(j[k].isString())return parseId(j[k].asString(),k);throw ValidationException(std::string(k)+" must be a positive integer");}
std::int64_t idParam(const HttpRequestPtr&r,const std::string&k){auto s=r->getParameter(k);return s.empty()?0:parseId(s,k);}
Json::Value publicUserJson(const User&u){Json::Value j;j["id"]=Json::Int64(u.id);j["full_name"]=u.fullName;j["bio"]=u.bio;j["location"]=u.location;j["experience_level"]=u.experienceLevel;j["profile_picture_path"]=u.profilePicturePath;return j;}
void addRating(Json::Value&j,const ReviewRepository&reviews,std::int64_t id){auto r=reviews.rating(id);if(r.second==0)j["averageRating"]=Json::nullValue;else j["averageRating"]=std::round(r.first*10.0)/10.0;j["reviewCount"]=Json::Int64(r.second);}
Json::Value adminUserJson(const User&u){auto j=publicUserJson(u);j["email"]=u.email;j["role"]=u.role;j["status"]=u.status;return j;}int integerParam(const HttpRequestPtr&r,const std::string&k,int fallback){auto s=r->getParameter(k);if(s.empty())return fallback;try{std::size_t n=0;int v=std::stoi(s,&n);if(n!=s.size())throw std::invalid_argument("invalid");return v;}catch(...){throw ValidationException("Invalid integer query parameter: "+k);}}
std::string avatarExtension(std::string_view b){if(b.size()>=3&&static_cast<unsigned char>(b[0])==0xff&&static_cast<unsigned char>(b[1])==0xd8&&static_cast<unsigned char>(b[2])==0xff)return ".jpg";if(b.size()>=8&&static_cast<unsigned char>(b[0])==0x89&&b.substr(1,7)=="PNG\r\n\x1a\n")return ".png";if(b.size()>=12&&b.substr(0,4)=="RIFF"&&b.substr(8,4)=="WEBP")return ".webp";return {};}
void cors(const HttpRequestPtr&req,const HttpResponsePtr&resp,const std::string&origin){if(req->getHeader("origin")==origin){resp->addHeader("Access-Control-Allow-Origin",origin);resp->addHeader("Vary","Origin");resp->addHeader("Access-Control-Allow-Headers","Authorization, Content-Type");resp->addHeader("Access-Control-Allow-Methods","GET, POST, PUT, PATCH, DELETE, OPTIONS");}}
}
int main(){
 if(sodium_init()<0){LOG_FATAL<<"libsodium initialization failed";return 1;}
 const char*secret=std::getenv("SKILLBRIDGE_JWT_SECRET");if(!secret||std::strlen(secret)<32){LOG_FATAL<<"SKILLBRIDGE_JWT_SECRET must be set and at least 32 characters";return 1;}
 try{
  const auto cfg=config();if(cfg.get("database_pool_size",1).asUInt()!=1)throw std::runtime_error("SQLite connection pool size must remain 1");const auto origin=cfg.get("cors_origin","http://localhost:5173").asString();
  const auto dbPath=cfg.get("database_path","backend/data/skillbridge.db").asString();std::filesystem::create_directories(std::filesystem::path(dbPath).parent_path());
  auto db=std::make_shared<DbSessionProvider>(dbPath);db->initialize("backend/db/schema.sql");
  Seeder(SeedRepository(db)).run(std::getenv("SKILLBRIDGE_ADMIN_EMAIL")?std::getenv("SKILLBRIDGE_ADMIN_EMAIL"):"",std::getenv("SKILLBRIDGE_ADMIN_PASSWORD")?std::getenv("SKILLBRIDGE_ADMIN_PASSWORD"):"",std::getenv("SKILLBRIDGE_SEED_PASSWORD")?std::getenv("SKILLBRIDGE_SEED_PASSWORD"):"",cfg.get("seed_sample_data",true).asBool(),"backend/db/seed.sql","backend/db/sample_users.json");
  auto users=std::make_shared<UserRepository>(db);auto auth=std::make_shared<AuthService>(*users,secret);auto authFilter=std::make_shared<AuthFilter>(auth);auto adminFilter=std::make_shared<AdminFilter>();auto skillService=std::make_shared<SkillService>(SkillRepository(db));auto userService=std::make_shared<UserService>(*users);const auto uploadDir=cfg.get("upload_dir","backend/uploads").asString();const auto maxUploadBytes=cfg.get("max_upload_size_bytes",2097152).asUInt64();auto adminService=std::make_shared<AdminService>(*users);
  auto notificationRepository=std::make_shared<NotificationRepository>(db);
  auto creatorRegistry=std::make_shared<NotificationCreatorRegistry>();
  creatorRegistry->registerCreator(EventType::RequestCreated,std::make_shared<ExchangeRequestNotificationCreator>());
  creatorRegistry->registerCreator(EventType::RequestAccepted,std::make_shared<RequestAcceptedNotificationCreator>());
  creatorRegistry->registerCreator(EventType::RequestRejected,std::make_shared<RequestRejectedNotificationCreator>());
  creatorRegistry->registerCreator(EventType::RequestCancelled,std::make_shared<RequestCancelledNotificationCreator>());
  creatorRegistry->registerCreator(EventType::RequestCompleted,std::make_shared<RequestCompletedNotificationCreator>());
  creatorRegistry->registerCreator(EventType::SessionScheduled,std::make_shared<SessionScheduledNotificationCreator>());
  creatorRegistry->registerCreator(EventType::SessionUpdated,std::make_shared<SessionUpdatedNotificationCreator>());
  creatorRegistry->registerCreator(EventType::SessionCancelled,std::make_shared<SessionCancelledNotificationCreator>());
  creatorRegistry->registerCreator(EventType::ReviewReceived,std::make_shared<ReviewReceivedNotificationCreator>());
  creatorRegistry->validateComplete();
  auto notificationManager=std::make_shared<NotificationManager>();
  notificationManager->attach(std::make_shared<UserNotificationObserver>(notificationRepository,creatorRegistry));
  auto notificationService=std::make_shared<NotificationService>(notificationRepository);
  NotificationController(authFilter,notificationService).registerRoutes();
  auto exchangeRequests=std::make_shared<ExchangeRequestRepository>(db);
  auto reviewRepository=std::make_shared<ReviewRepository>(db);
  auto reviewService=std::make_shared<ReviewService>(db,exchangeRequests,reviewRepository,notificationManager);
  ReviewController(authFilter,reviewService).registerRoutes();
  auto reportRepository=std::make_shared<ReportRepository>(db);
  auto reportService=std::make_shared<ReportService>(reportRepository,users);
  ReportController(authFilter,adminFilter,reportService).registerRoutes();
  auto sessionRepository=std::make_shared<SessionRepository>(db);
  auto exchangeService=std::make_shared<ExchangeRequestService>(db,users,exchangeRequests,sessionRepository,notificationManager);
  ExchangeRequestController(authFilter,exchangeService,adminFilter).registerRoutes();
  auto sessionService=std::make_shared<SessionService>(db,exchangeRequests,sessionRepository,notificationManager);
  SessionController(authFilter,sessionService).registerRoutes();
  auto strategyRegistry=std::make_shared<StrategyRegistry>();
  strategyRegistry->registerStrategy("mutual",std::make_shared<MutualSkillMatchingStrategy>());
  strategyRegistry->registerStrategy("weighted",std::make_shared<WeightedSkillMatchingStrategy>());
  const auto defaultStrategy=cfg.get("matching_strategy","mutual").asString();
  auto matchingService=std::make_shared<MatchingService>(users,std::make_shared<SkillRepository>(db),strategyRegistry->get(defaultStrategy));
  MatchingController(authFilter,matchingService,strategyRegistry,defaultStrategy).registerRoutes();

  app().setCustomErrorHandler([origin](HttpStatusCode code,const HttpRequestPtr&req){
   std::string errCode="HTTP_ERROR";std::string message="Request failed";
   if(code==k404NotFound){errCode="NOT_FOUND";message="Route not found";}
   else if(code==k405MethodNotAllowed){errCode="METHOD_NOT_ALLOWED";message="Method not allowed";}
   else if(code==k413RequestEntityTooLarge){errCode="PAYLOAD_TOO_LARGE";message="Request payload is too large";}
   auto r=fail(static_cast<int>(code),errCode,message);
   cors(req,r,origin);
   return r;
  });
  app().registerPreRoutingAdvice([origin](const HttpRequestPtr&req,AdviceCallback&&stop,AdviceChainCallback&&pass){
   const auto&path=req->path();
   if(path.rfind("/api/",0)==0){
    if(req->method()==Options){auto r=HttpResponse::newHttpResponse();r->setStatusCode(k204NoContent);cors(req,r,origin);stop(r);return;}
    pass();return;
   }
   if(path.rfind("/uploads/",0)==0){
    if((req->method()==Get||req->method()==Head)&&path.find("..")==std::string::npos&&path.find('\\')==std::string::npos&&path.find('/',9)==std::string::npos){pass();return;}
    auto r=fail(404,"NOT_FOUND","File not found");cors(req,r,origin);stop(r);return;
   }
   auto r=fail(404,"NOT_FOUND","Route not found");cors(req,r,origin);stop(r);
  });
  app().registerPostHandlingAdvice([origin](const HttpRequestPtr&req,const HttpResponsePtr&resp){
   cors(req,resp,origin);
   if(req->path().rfind("/uploads/",0)==0){resp->addHeader("X-Content-Type-Options","nosniff");resp->addHeader("Content-Security-Policy","default-src 'none'");}
  });
  app().registerHandler("/api/auth/register",[auth,authFilter](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb){
   auto j=req->getJsonObject();if(!j){cb(fail(400,"VALIDATION_ERROR","JSON body required"));return;}
   try{auto r=auth->registerUser(field(*j,"full_name"),field(*j,"email"),field(*j,"password"));cb(HttpResponse::newHttpJsonResponse(authJson(r)));}
   catch(const std::exception&e){cb(mapped(e));}
  },{Post});
  app().registerHandler("/api/auth/login",[auth,authFilter](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb){
   auto j=req->getJsonObject();if(!j){cb(fail(400,"VALIDATION_ERROR","JSON body required"));return;}
   try{auto r=auth->login(field(*j,"email"),field(*j,"password"));cb(HttpResponse::newHttpJsonResponse(authJson(r)));}
   catch(const std::exception&e){cb(mapped(e));}
  },{Post});

  app().registerHandler("/api/users/me/avatar",[authFilter,userService,uploadDir,maxUploadBytes](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb){
   std::string saved;
   try{
    auto u=authFilter->authenticate(req);MultiPartParser parser;if(parser.parse(req)!=0)throw ValidationException("Invalid multipart upload");
    const auto&files=parser.getFiles();if(files.size()!=1)throw ValidationException("Upload exactly one avatar image");
    const auto&file=files.front();if(file.fileLength()==0||file.fileLength()>maxUploadBytes)throw ValidationException("Avatar must be at most 2 MB");
    auto ext=avatarExtension(file.fileContent());if(ext.empty())throw ValidationException("Avatar must be a valid JPG, PNG, or WebP image");
    unsigned char random[16];randombytes_buf(random,sizeof(random));char name[33];sodium_bin2hex(name,sizeof(name),random,sizeof(random));saved=std::string(name)+ext;
    if(file.saveAs(saved)!=0)throw std::runtime_error("Could not save avatar");
    const auto newPath="/uploads/"+saved;userService->updateAvatarPath(u.id,newPath);
    if(!u.profilePicturePath.empty()){auto oldName=std::filesystem::path(u.profilePicturePath).filename();if(oldName!=saved){std::error_code ec;std::filesystem::remove(std::filesystem::path(uploadDir)/oldName,ec);if(ec)LOG_WARN<<"Could not remove previous avatar: "<<ec.message();}}
    Json::Value out;out["profile_picture_path"]=newPath;cb(HttpResponse::newHttpJsonResponse(out));
   }catch(const std::exception&e){if(!saved.empty()){std::error_code ec;std::filesystem::remove(std::filesystem::path(uploadDir)/saved,ec);}cb(mapped(e));}
  },{Post});
  app().registerHandler("/api/users",[authFilter,userService](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb){try{authFilter->authenticate(req);int p=integerParam(req,"page",1),n=integerParam(req,"pageSize",20);auto q=req->getParameter("search");auto skill=idParam(req,"skillId"),cat=idParam(req,"categoryId");auto rows=userService->browse(q,skill,cat,p,n);Json::Value items(Json::arrayValue);for(const auto&u:rows)items.append(publicUserJson(u));Json::Value out;out["items"]=items;out["page"]=p;out["pageSize"]=n;out["total"]=Json::Int64(userService->countBrowse(q,skill,cat));cb(HttpResponse::newHttpJsonResponse(out));}catch(const std::exception&e){cb(mapped(e));}},{Get});
  app().registerHandler("/api/users/{1}",[authFilter,userService,reviewRepository,skillService](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb,const std::string&id){try{authFilter->authenticate(req);auto u=userService->get(parseId(id,"userId"));if(!u||u->role!="user"||u->status!="active")throw NotFoundException("User not found");auto out=publicUserJson(*u);addRating(out,*reviewRepository,u->id);out["offeredSkills"]=Json::arrayValue;for(const auto&s:skillService->userSkills(u->id,true)){Json::Value x;x["skillId"]=Json::Int64(s.skillId);x["name"]=s.name;x["category"]=s.category;x["proficiency"]=s.level;out["offeredSkills"].append(x);}out["wantedSkills"]=Json::arrayValue;for(const auto&s:skillService->userSkills(u->id,false)){Json::Value x;x["skillId"]=Json::Int64(s.skillId);x["name"]=s.name;x["category"]=s.category;x["desired_level"]=s.level;out["wantedSkills"].append(x);}cb(HttpResponse::newHttpJsonResponse(out));}catch(const std::exception&e){cb(mapped(e));}},{Get});
  app().registerHandler("/api/users/me",[authFilter,userService,reviewRepository](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb){
   try{auto u=authFilter->authenticate(req);auto out=userJson(u);addRating(out,*reviewRepository,u.id);cb(HttpResponse::newHttpJsonResponse(out));}
   catch(const std::exception&e){cb(mapped(e));}
  },{Get});
  app().registerHandler("/api/users/me",[authFilter,userService,reviewRepository](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb){try{auto u=authFilter->authenticate(req);auto j=req->getJsonObject();if(!j)throw ValidationException("JSON body required");auto updated=userService->update(u.id,field(*j,"full_name"),field(*j,"bio"),field(*j,"location"),field(*j,"experience_level"));auto out=userJson(updated);addRating(out,*reviewRepository,updated.id);cb(HttpResponse::newHttpJsonResponse(out));}catch(const std::exception&e){cb(mapped(e));}},{Put});
  app().registerHandler("/api/admin/users",[authFilter,adminFilter,adminService](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb){try{auto actor=authFilter->authenticate(req);adminFilter->authorize(actor);int p=integerParam(req,"page",1),n=integerParam(req,"pageSize",20);Json::Value items(Json::arrayValue);for(const auto&u:adminService->users(p,n))items.append(adminUserJson(u));Json::Value out;out["items"]=items;out["page"]=p;out["pageSize"]=n;out["total"]=Json::Int64(adminService->countUsers());cb(HttpResponse::newHttpJsonResponse(out));}catch(const std::exception&e){cb(mapped(e));}},{Get});
  app().registerHandler("/api/admin/users/{1}/status",[authFilter,adminFilter,adminService](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb,const std::string&id){try{auto actor=authFilter->authenticate(req);adminFilter->authorize(actor);auto j=req->getJsonObject();if(!j)throw ValidationException("JSON body required");adminService->setUserStatus(actor,parseId(id,"userId"),field(*j,"status"));Json::Value out;out["status"]="updated";cb(HttpResponse::newHttpJsonResponse(out));}catch(const std::exception&e){cb(mapped(e));}},{Patch});
  app().registerHandler("/api/skills",[skillService](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb){
   try{auto p=integerParam(req,"page",1),n=integerParam(req,"pageSize",20);if(p<1||n<1||n>100)throw ValidationException("page must be positive and pageSize must be 1..100");std::optional<std::int64_t>cat;auto c=req->getParameter("categoryId");if(!c.empty())cat=parseId(c,"categoryId");auto q=req->getParameter("search");auto rows=skillService->list(q,cat,p,n);Json::Value items(Json::arrayValue);for(const auto&s:rows){Json::Value x;x["id"]=Json::Int64(s.id);x["name"]=s.name;x["category"]=s.category;items.append(x);}Json::Value out;out["items"]=items;out["page"]=p;out["pageSize"]=n;out["total"]=Json::Int64(skillService->count(q,cat));cb(HttpResponse::newHttpJsonResponse(out));}catch(const std::exception&e){cb(mapped(e));}
  },{Get});
  app().registerHandler("/api/skill-categories",[skillService](const HttpRequestPtr&,std::function<void(const HttpResponsePtr&)>&&cb){try{Json::Value out(Json::arrayValue);for(const auto&c:skillService->categories()){Json::Value x;x["id"]=Json::Int64(c.id);x["name"]=c.name;out.append(x);}cb(HttpResponse::newHttpJsonResponse(out));}catch(const std::exception&e){cb(mapped(e));}},{Get});
  app().registerHandler("/api/users/me/skills",[authFilter,adminFilter,skillService](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb){try{auto u=authFilter->authenticate(req);Json::Value out;out["offered"]=Json::arrayValue;out["wanted"]=Json::arrayValue;for(const auto&s:skillService->userSkills(u.id,true)){Json::Value x;x["skillId"]=Json::Int64(s.skillId);x["name"]=s.name;x["category"]=s.category;x["proficiency"]=s.level;out["offered"].append(x);}for(const auto&s:skillService->userSkills(u.id,false)){Json::Value x;x["skillId"]=Json::Int64(s.skillId);x["name"]=s.name;x["category"]=s.category;x["desired_level"]=s.level;out["wanted"].append(x);}cb(HttpResponse::newHttpJsonResponse(out));}catch(const std::exception&e){cb(mapped(e));}},{Get});
  app().registerHandler("/api/users/me/offered-skills",[authFilter,adminFilter,skillService](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb){try{auto u=authFilter->authenticate(req);auto j=req->getJsonObject();if(!j)throw ValidationException("JSON body required");auto id=idField(*j,"skillId");skillService->add(u.id,id,field(*j,"proficiency"),true);auto r=HttpResponse::newHttpResponse();r->setStatusCode(k201Created);cb(r);}catch(const std::exception&e){cb(mapped(e));}},{Post});
  app().registerHandler("/api/users/me/wanted-skills",[authFilter,adminFilter,skillService](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb){try{auto u=authFilter->authenticate(req);auto j=req->getJsonObject();if(!j)throw ValidationException("JSON body required");auto id=idField(*j,"skillId");skillService->add(u.id,id,field(*j,"desired_level"),false);auto r=HttpResponse::newHttpResponse();r->setStatusCode(k201Created);cb(r);}catch(const std::exception&e){cb(mapped(e));}},{Post});
  auto deleteSkill=[authFilter,skillService](bool offered){return[authFilter,skillService,offered](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb,const std::string&id){try{auto u=authFilter->authenticate(req);skillService->remove(u.id,parseId(id,"skillId"),offered);cb(HttpResponse::newHttpResponse());}catch(const std::exception&e){cb(mapped(e));}};};
  app().registerHandler("/api/users/me/offered-skills/{1}",deleteSkill(true),{Delete});
  app().registerHandler("/api/users/me/wanted-skills/{1}",deleteSkill(false),{Delete});

  app().registerHandler("/api/admin/skills",[authFilter,adminFilter,skillService](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb){try{auto actor=authFilter->authenticate(req);adminFilter->authorize(actor);auto j=req->getJsonObject();if(!j)throw ValidationException("JSON body required");auto id=skillService->create(field(*j,"name"),idField(*j,"categoryId"));Json::Value out;out["id"]=Json::Int64(id);auto r=HttpResponse::newHttpJsonResponse(out);r->setStatusCode(k201Created);cb(r);}catch(const std::exception&e){cb(mapped(e));}},{Post});
  app().registerHandler("/api/admin/skills/{1}",[authFilter,adminFilter,skillService](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb,const std::string&id){try{auto actor=authFilter->authenticate(req);adminFilter->authorize(actor);auto j=req->getJsonObject();if(!j)throw ValidationException("JSON body required");skillService->update(parseId(id,"skillId"),field(*j,"name"),idField(*j,"categoryId"));cb(HttpResponse::newHttpResponse());}catch(const std::exception&e){cb(mapped(e));}},{Put});
  app().registerHandler("/api/admin/skills/{1}",[authFilter,adminFilter,skillService](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb,const std::string&id){try{auto actor=authFilter->authenticate(req);adminFilter->authorize(actor);skillService->deleteSkill(parseId(id,"skillId"));cb(HttpResponse::newHttpResponse());}catch(const std::exception&e){cb(mapped(e));}},{Delete});
  app().registerHandler("/api/admin/skill-categories",[authFilter,adminFilter,skillService](const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&&cb){try{auto actor=authFilter->authenticate(req);adminFilter->authorize(actor);auto j=req->getJsonObject();if(!j)throw ValidationException("JSON body required");skillService->createCategory(field(*j,"name"));auto r=HttpResponse::newHttpResponse();r->setStatusCode(k201Created);cb(r);}catch(const std::exception&e){cb(mapped(e));}},{Post});
  std::filesystem::create_directories(cfg.get("upload_dir","backend/uploads").asString());
  app().setDocumentRoot("backend").setUploadPath(uploadDir).setClientMaxBodySize(static_cast<size_t>(maxUploadBytes+65536));
  app().addListener("0.0.0.0",static_cast<uint16_t>(cfg.get("port",8080).asUInt())).setThreadNum(1).run();
 }catch(const std::exception&e){LOG_FATAL<<e.what();return 1;}
}
