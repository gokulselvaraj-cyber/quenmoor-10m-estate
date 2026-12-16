// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullClaimRater::EmeaHullClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull claim");
    }
}

double EmeaHullClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullClaimRater::baseRate(const EmeaHullClaimInput& in) const {
    const double rate = lookup("EMEA_HULL_CLAIM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaHullClaimRater::validate(const EmeaHullClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaHullClaimRater::rateLoadingByClass(const EmeaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAIM.LOADINGBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullClaimRater::rateBrokerageForPeril(const EmeaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAIM.BROKERAGEFORPERIL", 1.25);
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

double EmeaHullClaimRater::rateDiscount(const EmeaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAIM.DISCOUNT", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullClaimRater::rateLevyByAge(const EmeaHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAIM.LEVYBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
