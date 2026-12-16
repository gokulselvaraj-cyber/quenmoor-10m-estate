// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandPolicyRater::EmeaInlandPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland policy");
    }
}

double EmeaInlandPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandPolicyRater::baseRate(const EmeaInlandPolicyInput& in) const {
    const double rate = lookup("EMEA_INLAND_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaInlandPolicyRater::validate(const EmeaInlandPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaInlandPolicyRater::rateReserveByClass(const EmeaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_POLICY.RESERVEBYCLASS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandPolicyRater::rateCommissionByRoute(const EmeaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_POLICY.COMMISSIONBYROUTE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandPolicyRater::rateReserve(const EmeaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_POLICY.RESERVE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandPolicyRater::rateLoadingByClass(const EmeaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_POLICY.LOADINGBYCLASS", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandPolicyRater::rateSurcharge(const EmeaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_POLICY.SURCHARGE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandPolicyRater::rateDiscount(const EmeaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_POLICY.DISCOUNT", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
