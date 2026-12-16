// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoLimitRater::ApacCargoLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo limit");
    }
}

double ApacCargoLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoLimitRater::baseRate(const ApacCargoLimitInput& in) const {
    const double rate = lookup("APAC_CARGO_LIMIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacCargoLimitRater::validate(const ApacCargoLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacCargoLimitRater::rateBrokerageByRoute(const ApacCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LIMIT.BROKERAGEBYROUTE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoLimitRater::rateCommissionByAge(const ApacCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LIMIT.COMMISSIONBYAGE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoLimitRater::rateLevyByAge(const ApacCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LIMIT.LEVYBYAGE", 0.85);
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

double ApacCargoLimitRater::rateDiscountForTerm(const ApacCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LIMIT.DISCOUNTFORTERM", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
