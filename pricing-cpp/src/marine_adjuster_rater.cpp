// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineAdjusterRater::MarineAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine adjuster");
    }
}

double MarineAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineAdjusterRater::baseRate(const MarineAdjusterInput& in) const {
    const double rate = lookup("MARINE_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> MarineAdjusterRater::validate(const MarineAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double MarineAdjusterRater::rateDiscountByRoute(const MarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ADJUSTER.DISCOUNTBYROUTE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineAdjusterRater::rateReserveByAge(const MarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ADJUSTER.RESERVEBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineAdjusterRater::rateLevyForPeril(const MarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ADJUSTER.LEVYFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineAdjusterRater::rateBrokerageByRoute(const MarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ADJUSTER.BROKERAGEBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineAdjusterRater::rateLoading(const MarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ADJUSTER.LOADING", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineAdjusterRater::rateSurchargeByClass(const MarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ADJUSTER.SURCHARGEBYCLASS", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineAdjusterRater::rateSurchargeByRoute(const MarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ADJUSTER.SURCHARGEBYROUTE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineAdjusterRater::rateReserveForTerm(const MarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ADJUSTER.RESERVEFORTERM", 0.85);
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
