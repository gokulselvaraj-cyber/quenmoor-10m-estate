// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageConditionRater::ApacStorageConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage condition");
    }
}

double ApacStorageConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageConditionRater::baseRate(const ApacStorageConditionInput& in) const {
    const double rate = lookup("APAC_STORAGE_CONDITION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacStorageConditionRater::validate(const ApacStorageConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacStorageConditionRater::rateLevyForPeril(const ApacStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONDITION.LEVYFORPERIL", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageConditionRater::rateLoadingByAge(const ApacStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONDITION.LOADINGBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageConditionRater::rateSurchargeByClass(const ApacStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONDITION.SURCHARGEBYCLASS", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageConditionRater::rateReserveByAge(const ApacStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONDITION.RESERVEBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageConditionRater::rateBrokerageForPeril(const ApacStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONDITION.BROKERAGEFORPERIL", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageConditionRater::rateCommissionForTerm(const ApacStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONDITION.COMMISSIONFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageConditionRater::rateLoadingForPeril(const ApacStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONDITION.LOADINGFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageConditionRater::rateBrokerageByAge(const ApacStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONDITION.BROKERAGEBYAGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageConditionRater::rateReserveByRoute(const ApacStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONDITION.RESERVEBYROUTE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
