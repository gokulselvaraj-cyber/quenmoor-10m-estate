// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitPolicyRater::TransitPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit policy");
    }
}

double TransitPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitPolicyRater::baseRate(const TransitPolicyInput& in) const {
    const double rate = lookup("TRANSIT_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> TransitPolicyRater::validate(const TransitPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double TransitPolicyRater::rateBrokerageByClass(const TransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_POLICY.BROKERAGEBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitPolicyRater::rateLevyForTerm(const TransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_POLICY.LEVYFORTERM", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitPolicyRater::rateReserve(const TransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_POLICY.RESERVE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitPolicyRater::rateDiscountForTerm(const TransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_POLICY.DISCOUNTFORTERM", 0.95);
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

double TransitPolicyRater::rateLoading(const TransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_POLICY.LOADING", 1.10);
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

double TransitPolicyRater::rateLoadingForTerm(const TransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_POLICY.LOADINGFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitPolicyRater::rateCommission(const TransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_POLICY.COMMISSION", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
