#include "NotificationController.h"
#include "../utils/ErrorMapper.h"
#include <drogon/drogon.h>
using namespace drogon;
namespace skillbridge {
namespace {
int queryInt(const HttpRequestPtr&r,const std::string&key,int fallback){auto text=r->getParameter(key);if(text.empty())return fallback;try{std::size_t n=0;int value=std::stoi(text,&n);if(n!=text.size())throw std::invalid_argument("bad");return value;}catch(...){throw ValidationException("Invalid "+key);}}
HttpResponsePtr errorResponse(const std::exception&e){auto m=ErrorMapper::map(e);if(m.status==500)LOG_ERROR<<e.what();auto r=HttpResponse::newHttpJsonResponse(ErrorMapper::body(e));r->setStatusCode(static_cast<HttpStatusCode>(m.status));return r;}
Json::Value notificationJson(const Notification&n){Json::Value j;j["id"]=Json::Int64(n.id);j["type"]=n.type;j["title"]=n.title;j["message"]=n.message;if(n.relatedEntityId)j["related_entity_id"]=Json::Int64(*n.relatedEntityId);else j["related_entity_id"]=Json::nullValue;j["is_read"]=n.isRead;j["created_at"]=n.createdAt;return j;}
}
void NotificationController::registerRoutes()const{
 auto auth=auth_;auto service=service_;
 app().registerHandler("/api/notifications",[auth,service](const HttpRequestPtr&r,std::function<void(const HttpResponsePtr&)>&&cb){try{auto user=auth->authenticate(r);int page=queryInt(r,"page",1),size=queryInt(r,"pageSize",20);Json::Value items(Json::arrayValue);for(const auto&n:service->list(user.id,page,size))items.append(notificationJson(n));Json::Value out;out["items"]=items;out["page"]=page;out["pageSize"]=size;out["total"]=Json::Int64(service->count(user.id));cb(HttpResponse::newHttpJsonResponse(out));}catch(const std::exception&e){cb(errorResponse(e));}},{Get});
 app().registerHandler("/api/notifications/unread-count",[auth,service](const HttpRequestPtr&r,std::function<void(const HttpResponsePtr&)>&&cb){try{auto user=auth->authenticate(r);Json::Value out;out["unreadCount"]=Json::Int64(service->unreadCount(user.id));cb(HttpResponse::newHttpJsonResponse(out));}catch(const std::exception&e){cb(errorResponse(e));}},{Get});
 app().registerHandler("/api/notifications/{1}/read",[auth,service](const HttpRequestPtr&r,std::function<void(const HttpResponsePtr&)>&&cb,const std::string&id){try{auto user=auth->authenticate(r);std::size_t n=0;auto value=std::stoll(id,&n);if(n!=id.size()||value<=0)throw ValidationException("Invalid notification id");service->markRead(value,user.id);auto response=HttpResponse::newHttpResponse();response->setStatusCode(k204NoContent);cb(response);}catch(const std::exception&e){cb(errorResponse(e));}},{Patch});
 app().registerHandler("/api/notifications/read-all",[auth,service](const HttpRequestPtr&r,std::function<void(const HttpResponsePtr&)>&&cb){try{auto user=auth->authenticate(r);Json::Value out;out["updated"]=Json::Int64(service->markAllRead(user.id));cb(HttpResponse::newHttpJsonResponse(out));}catch(const std::exception&e){cb(errorResponse(e));}},{Patch});
}
}
