// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarinePolicyRater::NordicMarinePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine policy");
    }
}

double NordicMarinePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarinePolicyRater::baseRate(const NordicMarinePolicyInput& in) const {
    const double rate = lookup("NORDIC_MARINE_POLICY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicMarinePolicyRater::validate(const NordicMarinePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicMarinePolicyRater::rateDiscountForTerm(const NordicMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_POLICY.DISCOUNTFORTERM", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarinePolicyRater::rateSurchargeByClass(const NordicMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_POLICY.SURCHARGEBYCLASS", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarinePolicyRater::rateExcessForPeril(const NordicMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_POLICY.EXCESSFORPERIL", 0.85);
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

double NordicMarinePolicyRater::rateSurchargeByAge(const NordicMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_POLICY.SURCHARGEBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarinePolicyRater::rateReserveForTerm(const NordicMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_POLICY.RESERVEFORTERM", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
