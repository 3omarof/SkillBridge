#pragma once
#include "../repositories/SeedRepository.h"
namespace skillbridge {
class Seeder {
 public:
 explicit Seeder(SeedRepository repository):repository_(std::move(repository)){}
 void run(const std::string&,const std::string&,const std::string&,bool,const std::string&,const std::string&)const;
 private:SeedRepository repository_;
};
}
