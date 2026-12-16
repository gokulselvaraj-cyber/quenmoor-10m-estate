// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandExclusionRater::ApacInlandExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland exclusion");
    }
}

double ApacInlandExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandExclusionRater::baseRate(const ApacInlandExclusionInput& in) const {
    const double rate = lookup("APAC_INLAND_EXCLUSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacInlandExclusionRater::validate(const ApacInlandExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacInlandExclusionRater::rateLoadingByAge(const ApacInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXCLUSION.LOADINGBYAGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandExclusionRater::rateReserveByRoute(const ApacInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXCLUSION.RESERVEBYROUTE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandExclusionRater::rateExcess(const ApacInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXCLUSION.EXCESS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandExclusionRater::rateLevyForTerm(const ApacInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXCLUSION.LEVYFORTERM", 1.10);
    if (in.rate_pct > 1000) {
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
