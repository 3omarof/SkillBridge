#include "DbSessionProvider.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
namespace skillbridge {
namespace {
void exec(sqlite3*db,const char*sql){char*e=nullptr;if(sqlite3_exec(db,sql,nullptr,nullptr,&e)!=SQLITE_OK){std::string m=e?e:sqlite3_errmsg(db);sqlite3_free(e);throw std::runtime_error(m);}}
int schemaVersion(sqlite3*db){sqlite3_stmt*s=nullptr;if(sqlite3_prepare_v2(db,"PRAGMA user_version",-1,&s,nullptr)!=SQLITE_OK)throw std::runtime_error(sqlite3_errmsg(db));int v=sqlite3_step(s)==SQLITE_ROW?sqlite3_column_int(s,0):0;sqlite3_finalize(s);return v;}
}
DbSessionProvider::DbSessionProvider(const std::string& path){
 if(sqlite3_open_v2(path.c_str(),&db_,SQLITE_OPEN_READWRITE|SQLITE_OPEN_CREATE|SQLITE_OPEN_FULLMUTEX,nullptr)!=SQLITE_OK){std::string e=db_?sqlite3_errmsg(db_):"SQLite open failed";if(db_)sqlite3_close(db_);db_=nullptr;throw std::runtime_error(e);}
 sqlite3_busy_timeout(db_,5000);exec(db_,"PRAGMA foreign_keys=ON;");
}
DbSessionProvider::~DbSessionProvider(){if(db_)sqlite3_close(db_);}
void DbSessionProvider::initialize(const std::string&p){
 std::lock_guard<std::recursive_mutex>lock(mutex_);if(schemaVersion(db_)>=1)return;
 std::ifstream f(p);if(!f)throw std::runtime_error("Cannot read schema: "+p);std::ostringstream text;text<<f.rdbuf();
 exec(db_,"BEGIN IMMEDIATE;");
 try{exec(db_,text.str().c_str());exec(db_,"PRAGMA user_version=1;");exec(db_,"COMMIT;");}
 catch(...){sqlite3_exec(db_,"ROLLBACK;",nullptr,nullptr,nullptr);throw;}
}
}
