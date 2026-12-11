#include "PasswordHasher.h"
#include <sodium.h>
#include <stdexcept>
namespace skillbridge {
std::string PasswordHasher::hash(const std::string&p){char h[crypto_pwhash_STRBYTES];if(crypto_pwhash_str(h,p.c_str(),p.size(),crypto_pwhash_OPSLIMIT_INTERACTIVE,crypto_pwhash_MEMLIMIT_INTERACTIVE)!=0)throw std::runtime_error("Argon2id password hashing failed");return h;}
bool PasswordHasher::verify(const std::string&h,const std::string&p)noexcept{return crypto_pwhash_str_verify(h.c_str(),p.c_str(),p.size())==0;}
}
