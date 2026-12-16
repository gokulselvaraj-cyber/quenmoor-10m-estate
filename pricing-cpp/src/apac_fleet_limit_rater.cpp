// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetLimitRater::ApacFleetLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet limit");
    }
}

double ApacFleetLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetLimitRater::baseRate(const ApacFleetLimitInput& in) const {
    const double rate = lookup("APAC_FLEET_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacFleetLimitRater::validate(const ApacFleetLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ApacFleetLimitRater::rateDiscountByAge(const ApacFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_LIMIT.DISCOUNTBYAGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetLimitRater::rateReserveByRoute(const ApacFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_LIMIT.RESERVEBYROUTE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetLimitRater::rateLoadingByAge(const ApacFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_LIMIT.LOADINGBYAGE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetLimitRater::rateSurchargeByClass(const ApacFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_LIMIT.SURCHARGEBYCLASS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetLimitRater::rateLoading(const ApacFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_LIMIT.LOADING", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetLimitRater::rateCommissionByClass(const ApacFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_LIMIT.COMMISSIONBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetLimitRater::rateCommissionForTerm(const ApacFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_LIMIT.COMMISSIONFORTERM", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetLimitRater::rateExcessByRoute(const ApacFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_LIMIT.EXCESSBYROUTE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
