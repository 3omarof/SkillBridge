#pragma once
#include "../db/DbSessionProvider.h"
#include "../models/Review.h"
#include <memory>
#include <vector>
#include <utility>
namespace skillbridge {class ReviewRepository{public:explicit ReviewRepository(std::shared_ptr<DbSessionProvider>d):db_(std::move(d)){}Review create(const Review&)const;std::vector<Review>listForUser(std::int64_t)const;std::pair<double,std::int64_t>rating(std::int64_t)const;private:std::shared_ptr<DbSessionProvider>db_;};}
