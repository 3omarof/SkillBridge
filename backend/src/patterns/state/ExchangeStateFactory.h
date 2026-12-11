#pragma once
#include "IExchangeState.h"
#include <memory>
#include <string>
namespace skillbridge {class ExchangeStateFactory{public:static std::unique_ptr<IExchangeState>fromString(const std::string&);};}
