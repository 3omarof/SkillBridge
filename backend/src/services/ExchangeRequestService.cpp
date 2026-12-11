#include "ExchangeRequestService.h"
#include "../db/TransactionScope.h"
#include "../models/DomainEvent.h"
#include "../utils/Errors.h"
#include <drogon/drogon.h>
namespace skillbridge {
ExchangeRequestService::ExchangeRequestService(std::shared_ptr<DbSessionProvider>d,std::shared_ptr<UserRepository>u,std::shared_ptr<ExchangeRequestRepository>r,std::shared_ptr<SessionRepository>s,std::shared_ptr<NotificationManager>n):db_(std::move(d)),users_(std::move(u)),requests_(std::move(r)),sessions_(std::move(s)),notifications_(std::move(n)){}
ExchangeRequest ExchangeRequestService::create(std::int64_t sender,std::int64_t receiver,const std::string&message)const{
 if(sender==receiver)throw ValidationException("An exchange request cannot be sent to yourself");
 TransactionScope tx(db_);auto from=users_->findById(sender),to=users_->findById(receiver);
 if(!from||!to)throw NotFoundException("User not found");
 if(from->role!="user"||to->role!="user"||from->status!="active"||to->status!="active")throw ValidationException("Exchange requests require active non-admin users");
 if(requests_->activeBetween(sender,receiver))throw ConflictException("An active request already exists between these users");
 auto request=requests_->create(sender,receiver,message);notifications_->notify({EventType::RequestCreated,sender,receiver,request.id,{{"message",message.empty()?from->fullName+" sent you an exchange request.":message}}});tx.commit();return request;
}
std::vector<ExchangeRequest>ExchangeRequestService::list(std::int64_t id,bool incoming)const{return requests_->list(id,incoming);}
std::vector<std::string>ExchangeRequestService::allowedActions(const ExchangeRequest&r,std::int64_t actor)const{if(actor!=r.senderId&&actor!=r.receiverId)return {};ExchangeContext ctx{r.senderId,r.receiverId,sessions_->hasCompletedSession(r.id)};return r.allowedActions(ctx,actor);}
ExchangeRequest ExchangeRequestService::transition(std::int64_t id,std::int64_t actor,const std::string&action)const{
 TransactionScope tx(db_);auto r=requests_->find(id);if(actor!=r.senderId&&actor!=r.receiverId)throw NotFoundException("Exchange request not found");
 ExchangeContext ctx{r.senderId,r.receiverId,sessions_->hasCompletedSession(r.id)};std::string event;const bool wasAccepted=r.isAccepted();
 if(action=="accept"){r.accept(ctx,actor);event=EventType::RequestAccepted;}
 else if(action=="reject"){r.reject(ctx,actor);event=EventType::RequestRejected;}
 else if(action=="cancel"){r.cancel(ctx,actor);event=EventType::RequestCancelled;if(wasAccepted){for(const auto&session:sessions_->cancelOpenForExchange(r.id)){const auto recipient=actor==session.teacherId?session.learnerId:session.teacherId;notifications_->notify({EventType::SessionCancelled,actor,recipient,session.id,{}});}}}
 else if(action=="complete"){r.complete(ctx,actor);event=EventType::RequestCompleted;}
 else throw ValidationException("Unknown exchange request action");
 LOG_DEBUG<<"Exchange state transition id="<<r.id<<" actor="<<actor<<" state="<<r.statusName();requests_->save(r);auto recipient=actor==r.senderId?r.receiverId:r.senderId;notifications_->notify({event,actor,recipient,r.id,{}});LOG_DEBUG<<"Exchange transaction committing id="<<r.id;tx.commit();LOG_DEBUG<<"Exchange transaction committed id="<<r.id;return r;
}
}
