#pragma once
#include "../db/DbSessionProvider.h"
#include "../models/Report.h"
#include <memory>
#include <vector>
#include <utility>
namespace skillbridge {struct DashboardStats{std::int64_t totalUsers{},activeUsers{},suspendedUsers{},completedSessions{},openReports{};std::vector<std::pair<std::string,std::int64_t>>requestsByStatus,topOffered,topWanted;};class ReportRepository{public:explicit ReportRepository(std::shared_ptr<DbSessionProvider>d):db_(std::move(d)){}Report create(const Report&)const;std::vector<Report>list(const std::string&)const;void update(std::int64_t,const std::string&,const std::string&)const;DashboardStats dashboard()const;private:std::shared_ptr<DbSessionProvider>db_;};}
