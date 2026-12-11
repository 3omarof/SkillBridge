#include "TransactionScope.h"
#include <stdexcept>
namespace skillbridge {
TransactionScope::TransactionScope(std::shared_ptr<DbSessionProvider>db):db_(std::move(db)),lock_(db_->mutex()){
 char*e=nullptr;if(sqlite3_exec(db_->connection(),"BEGIN IMMEDIATE;",nullptr,nullptr,&e)!=SQLITE_OK){std::string m=e?e:sqlite3_errmsg(db_->connection());sqlite3_free(e);throw std::runtime_error("Could not begin transaction: "+m);}
}
TransactionScope::~TransactionScope(){if(active_)sqlite3_exec(db_->connection(),"ROLLBACK;",nullptr,nullptr,nullptr);}
void TransactionScope::commit(){if(!active_)throw std::logic_error("Transaction is already closed");char*e=nullptr;if(sqlite3_exec(db_->connection(),"COMMIT;",nullptr,nullptr,&e)!=SQLITE_OK){std::string m=e?e:sqlite3_errmsg(db_->connection());sqlite3_free(e);throw std::runtime_error("Could not commit transaction: "+m);}active_=false;}
}
