// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineLimitRater::NordicMarineLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine limit");
    }
}

double NordicMarineLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineLimitRater::baseRate(const NordicMarineLimitInput& in) const {
    const double rate = lookup("NORDIC_MARINE_LIMIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicMarineLimitRater::validate(const NordicMarineLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double NordicMarineLimitRater::rateLoadingForPeril(const NordicMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LIMIT.LOADINGFORPERIL", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineLimitRater::rateExcessForTerm(const NordicMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LIMIT.EXCESSFORTERM", 0.85);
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

double NordicMarineLimitRater::rateExcessForPeril(const NordicMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LIMIT.EXCESSFORPERIL", 0.95);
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

double NordicMarineLimitRater::rateLoadingForTerm(const NordicMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LIMIT.LOADINGFORTERM", 1.00);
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

double NordicMarineLimitRater::rateLevyForTerm(const NordicMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LIMIT.LEVYFORTERM", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineLimitRater::rateExcessByRoute(const NordicMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LIMIT.EXCESSBYROUTE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
