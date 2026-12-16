// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandWarrantyRater::AmerInlandWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland warranty");
    }
}

double AmerInlandWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandWarrantyRater::baseRate(const AmerInlandWarrantyInput& in) const {
    const double rate = lookup("AMER_INLAND_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerInlandWarrantyRater::validate(const AmerInlandWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerInlandWarrantyRater::rateCommissionForTerm(const AmerInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_WARRANTY.COMMISSIONFORTERM", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandWarrantyRater::rateExcessByRoute(const AmerInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_WARRANTY.EXCESSBYROUTE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandWarrantyRater::rateCommissionByClass(const AmerInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_WARRANTY.COMMISSIONBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandWarrantyRater::rateExcess(const AmerInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_WARRANTY.EXCESS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandWarrantyRater::rateExcessForTerm(const AmerInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_WARRANTY.EXCESSFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandWarrantyRater::rateCommissionByRoute(const AmerInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_WARRANTY.COMMISSIONBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
