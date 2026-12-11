#include "NotificationCreators.h"
#include "../../utils/Errors.h"
#include <utility>
namespace skillbridge {
namespace {
template<class T>std::unique_ptr<Notification> make(const DomainEvent&e,const char*title,const char*message){auto n=std::make_unique<T>();n->type=e.type;n->userId=e.recipientId;n->relatedEntityId=e.relatedEntityId;n->title=title;auto it=e.payload.find("message");n->message=it==e.payload.end()?message:it->second;return n;}
}
#define CREATOR_IMPL(Creator,Model,Title,Message) std::unique_ptr<Notification>Creator::createNotification(const DomainEvent&e)const{return make<Model>(e,Title,Message);}
CREATOR_IMPL(ExchangeRequestNotificationCreator,ExchangeRequestNotification,"New exchange request","You received a new skill exchange request.")
CREATOR_IMPL(RequestAcceptedNotificationCreator,RequestAcceptedNotification,"Exchange request accepted","Your skill exchange request was accepted.")
CREATOR_IMPL(RequestRejectedNotificationCreator,RequestRejectedNotification,"Exchange request declined","Your skill exchange request was declined.")
CREATOR_IMPL(RequestCancelledNotificationCreator,RequestCancelledNotification,"Exchange request cancelled","A skill exchange request was cancelled.")
CREATOR_IMPL(RequestCompletedNotificationCreator,RequestCompletedNotification,"Exchange completed","Your skill exchange was marked completed.")
CREATOR_IMPL(SessionScheduledNotificationCreator,SessionScheduledNotification,"Learning session scheduled","A learning session was scheduled.")
CREATOR_IMPL(SessionUpdatedNotificationCreator,SessionUpdatedNotification,"Learning session updated","A learning session was updated.")
CREATOR_IMPL(SessionCancelledNotificationCreator,SessionCancelledNotification,"Learning session cancelled","A learning session was cancelled.")
CREATOR_IMPL(ReviewReceivedNotificationCreator,ReviewReceivedNotification,"New review received","You received a review from your exchange partner.")
#undef CREATOR_IMPL
}
