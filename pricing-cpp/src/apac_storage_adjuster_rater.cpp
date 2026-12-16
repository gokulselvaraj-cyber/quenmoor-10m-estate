// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageAdjusterRater::ApacStorageAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage adjuster");
    }
}

double ApacStorageAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageAdjusterRater::baseRate(const ApacStorageAdjusterInput& in) const {
    const double rate = lookup("APAC_STORAGE_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacStorageAdjusterRater::validate(const ApacStorageAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacStorageAdjusterRater::rateBrokerageForPeril(const ApacStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ADJUSTER.BROKERAGEFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageAdjusterRater::rateSurchargeByRoute(const ApacStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ADJUSTER.SURCHARGEBYROUTE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageAdjusterRater::rateBrokerageByRoute(const ApacStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ADJUSTER.BROKERAGEBYROUTE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageAdjusterRater::rateDiscountForPeril(const ApacStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ADJUSTER.DISCOUNTFORPERIL", 1.00);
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

double ApacStorageAdjusterRater::rateLoadingByAge(const ApacStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ADJUSTER.LOADINGBYAGE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageAdjusterRater::rateLoadingByRoute(const ApacStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ADJUSTER.LOADINGBYROUTE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
