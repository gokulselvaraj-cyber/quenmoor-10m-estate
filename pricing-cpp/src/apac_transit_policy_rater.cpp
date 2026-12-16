// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitPolicyRater::ApacTransitPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit policy");
    }
}

double ApacTransitPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitPolicyRater::baseRate(const ApacTransitPolicyInput& in) const {
    const double rate = lookup("APAC_TRANSIT_POLICY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacTransitPolicyRater::validate(const ApacTransitPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacTransitPolicyRater::rateBrokerageForPeril(const ApacTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_POLICY.BROKERAGEFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitPolicyRater::rateReserve(const ApacTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_POLICY.RESERVE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitPolicyRater::rateCommissionForTerm(const ApacTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_POLICY.COMMISSIONFORTERM", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitPolicyRater::rateExcessForTerm(const ApacTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_POLICY.EXCESSFORTERM", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitPolicyRater::rateLevy(const ApacTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_POLICY.LEVY", 1.00);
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

}  // namespace qnm::pricing
