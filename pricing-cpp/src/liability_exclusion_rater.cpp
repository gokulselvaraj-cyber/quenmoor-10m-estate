// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityExclusionRater::LiabilityExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability exclusion");
    }
}

double LiabilityExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityExclusionRater::baseRate(const LiabilityExclusionInput& in) const {
    const double rate = lookup("LIABILITY_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> LiabilityExclusionRater::validate(const LiabilityExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double LiabilityExclusionRater::rateCommissionForPeril(const LiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXCLUSION.COMMISSIONFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityExclusionRater::rateLevyByRoute(const LiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXCLUSION.LEVYBYROUTE", 0.95);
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

double LiabilityExclusionRater::rateSurchargeByAge(const LiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXCLUSION.SURCHARGEBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityExclusionRater::rateSurchargeForTerm(const LiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXCLUSION.SURCHARGEFORTERM", 1.25);
    if (in.line_count > 25000000) {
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
