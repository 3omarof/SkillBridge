#pragma once
#include "../repositories/ReportRepository.h"
#include "../repositories/UserRepository.h"
#include "../utils/Errors.h"
namespace skillbridge{class ReportService{public:ReportService(std::shared_ptr<ReportRepository>r,std::shared_ptr<UserRepository>u):repository_(std::move(r)),users_(std::move(u)){}Report create(std::int64_t,std::int64_t,const std::string&)const;std::vector<Report>list(const std::string&)const;void update(std::int64_t,const std::string&,const std::string&)const;DashboardStats dashboard()const{return repository_->dashboard();}private:std::shared_ptr<ReportRepository>repository_;std::shared_ptr<UserRepository>users_;};}
