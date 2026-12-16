// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarinePolicyRater::MarinePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine policy");
    }
}

double MarinePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarinePolicyRater::baseRate(const MarinePolicyInput& in) const {
    const double rate = lookup("MARINE_POLICY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> MarinePolicyRater::validate(const MarinePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double MarinePolicyRater::rateSurchargeForPeril(const MarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_POLICY.SURCHARGEFORPERIL", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarinePolicyRater::rateLoading(const MarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_POLICY.LOADING", 1.10);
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

double MarinePolicyRater::rateDiscountForTerm(const MarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_POLICY.DISCOUNTFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarinePolicyRater::rateCommission(const MarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_POLICY.COMMISSION", 0.85);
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

double MarinePolicyRater::rateBrokerageByClass(const MarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_POLICY.BROKERAGEBYCLASS", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarinePolicyRater::rateLevyByAge(const MarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_POLICY.LEVYBYAGE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarinePolicyRater::rateLoadingByRoute(const MarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_POLICY.LOADINGBYROUTE", 0.85);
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

double MarinePolicyRater::rateDiscountByAge(const MarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_POLICY.DISCOUNTBYAGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
