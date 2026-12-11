#include "SeedRepository.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
namespace skillbridge {
namespace {
void exec(sqlite3*db,const std::string&q){char*e=nullptr;if(sqlite3_exec(db,q.c_str(),nullptr,nullptr,&e)!=SQLITE_OK){std::string m=e?e:sqlite3_errmsg(db);sqlite3_free(e);throw std::runtime_error(m);}}
sqlite3_stmt* prepare(sqlite3*db,const char*q){sqlite3_stmt*s=nullptr;if(sqlite3_prepare_v2(db,q,-1,&s,nullptr)!=SQLITE_OK)throw std::runtime_error(sqlite3_errmsg(db));return s;}
void bind(sqlite3_stmt*s,int i,const std::string&v){sqlite3_bind_text(s,i,v.c_str(),-1,SQLITE_TRANSIENT);}
}
bool SeedRepository::usersEmpty()const{std::lock_guard<std::recursive_mutex>l(db_->mutex());auto s=prepare(db_->connection(),"SELECT COUNT(*) FROM users");bool empty=sqlite3_step(s)==SQLITE_ROW&&sqlite3_column_int64(s,0)==0;sqlite3_finalize(s);return empty;}
bool SeedRepository::hasAdmin()const{std::lock_guard<std::recursive_mutex>l(db_->mutex());auto s=prepare(db_->connection(),"SELECT 1 FROM users WHERE role='admin' LIMIT 1");bool yes=sqlite3_step(s)==SQLITE_ROW;sqlite3_finalize(s);return yes;}
void SeedRepository::runCatalog(const std::string&p)const{std::ifstream f(p);if(!f)throw std::runtime_error("Cannot read catalog seed: "+p);std::ostringstream q;q<<f.rdbuf();std::lock_guard<std::recursive_mutex>l(db_->mutex());exec(db_->connection(),q.str());}
void SeedRepository::insertAdmin(const std::string&e,const std::string&h)const{std::lock_guard<std::recursive_mutex>l(db_->mutex());auto s=prepare(db_->connection(),"INSERT INTO users(full_name,email,password_hash,role) VALUES('SkillBridge Administrator',?,?, 'admin')");bind(s,1,e);bind(s,2,h);if(sqlite3_step(s)!=SQLITE_DONE){auto m=std::string(sqlite3_errmsg(db_->connection()));sqlite3_finalize(s);throw std::runtime_error(m);}sqlite3_finalize(s);}
std::int64_t SeedRepository::insertSampleUser(const std::string&n,const std::string&e,const std::string&h,const std::string&bio,const std::string&loc,const std::string&lvl)const{
 std::lock_guard<std::recursive_mutex>l(db_->mutex());auto s=prepare(db_->connection(),"INSERT INTO users(full_name,email,password_hash,bio,location,experience_level) VALUES(?,?,?,?,?,?)");bind(s,1,n);bind(s,2,e);bind(s,3,h);bind(s,4,bio);bind(s,5,loc);bind(s,6,lvl);if(sqlite3_step(s)!=SQLITE_DONE){auto m=std::string(sqlite3_errmsg(db_->connection()));sqlite3_finalize(s);throw std::runtime_error(m);}sqlite3_finalize(s);return sqlite3_last_insert_rowid(db_->connection());
}
namespace {
void addSkill(std::shared_ptr<DbSessionProvider>db,std::int64_t uid,const std::string&skill,const std::string&category,const std::string&level,bool offered){
 std::lock_guard<std::recursive_mutex>l(db->mutex());auto s=prepare(db->connection(),"SELECT s.id FROM skills s JOIN skill_categories c ON c.id=s.category_id WHERE s.name=? AND c.name=?");bind(s,1,skill);bind(s,2,category);if(sqlite3_step(s)!=SQLITE_ROW){sqlite3_finalize(s);throw std::runtime_error("Sample data references missing skill "+skill);}auto sid=sqlite3_column_int64(s,0);sqlite3_finalize(s);
 s=prepare(db->connection(),offered?"INSERT INTO user_offered_skills(user_id,skill_id,proficiency) VALUES(?,?,?)":"INSERT INTO user_wanted_skills(user_id,skill_id,desired_level) VALUES(?,?,?)");sqlite3_bind_int64(s,1,uid);sqlite3_bind_int64(s,2,sid);bind(s,3,level);if(sqlite3_step(s)!=SQLITE_DONE){auto m=std::string(sqlite3_errmsg(db->connection()));sqlite3_finalize(s);throw std::runtime_error(m);}sqlite3_finalize(s);
}
}
void SeedRepository::addOffered(std::int64_t u,const std::string&s,const std::string&c,const std::string&p)const{addSkill(db_,u,s,c,p,true);}
void SeedRepository::addWanted(std::int64_t u,const std::string&s,const std::string&c,const std::string&p)const{addSkill(db_,u,s,c,p,false);}
}
