// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityExclusionRater::NordicLiabilityExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability exclusion");
    }
}

double NordicLiabilityExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityExclusionRater::baseRate(const NordicLiabilityExclusionInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_EXCLUSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicLiabilityExclusionRater::validate(const NordicLiabilityExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicLiabilityExclusionRater::rateCommissionByClass(const NordicLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXCLUSION.COMMISSIONBYCLASS", 1.25);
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

double NordicLiabilityExclusionRater::rateDiscount(const NordicLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXCLUSION.DISCOUNT", 1.10);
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

double NordicLiabilityExclusionRater::rateCommissionByRoute(const NordicLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXCLUSION.COMMISSIONBYROUTE", 1.00);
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

double NordicLiabilityExclusionRater::rateExcessByAge(const NordicLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXCLUSION.EXCESSBYAGE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityExclusionRater::rateDiscountForTerm(const NordicLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXCLUSION.DISCOUNTFORTERM", 1.00);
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

}  // namespace qnm::pricing
