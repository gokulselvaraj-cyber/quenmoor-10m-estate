// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilitySlipRater::LiabilitySlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability slip");
    }
}

double LiabilitySlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilitySlipRater::baseRate(const LiabilitySlipInput& in) const {
    const double rate = lookup("LIABILITY_SLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> LiabilitySlipRater::validate(const LiabilitySlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double LiabilitySlipRater::rateSurchargeByRoute(const LiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SLIP.SURCHARGEBYROUTE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilitySlipRater::rateLoadingByAge(const LiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SLIP.LOADINGBYAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilitySlipRater::rateLoadingByRoute(const LiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SLIP.LOADINGBYROUTE", 1.10);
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

double LiabilitySlipRater::rateExcessForTerm(const LiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SLIP.EXCESSFORTERM", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilitySlipRater::rateDiscount(const LiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SLIP.DISCOUNT", 1.00);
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
