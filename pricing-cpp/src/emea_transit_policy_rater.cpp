// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitPolicyRater::EmeaTransitPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit policy");
    }
}

double EmeaTransitPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitPolicyRater::baseRate(const EmeaTransitPolicyInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_POLICY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaTransitPolicyRater::validate(const EmeaTransitPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaTransitPolicyRater::rateLoadingForPeril(const EmeaTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_POLICY.LOADINGFORPERIL", 1.00);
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

double EmeaTransitPolicyRater::rateLevyByClass(const EmeaTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_POLICY.LEVYBYCLASS", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitPolicyRater::rateBrokerage(const EmeaTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_POLICY.BROKERAGE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitPolicyRater::rateDiscountForTerm(const EmeaTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_POLICY.DISCOUNTFORTERM", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitPolicyRater::rateSurchargeByAge(const EmeaTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_POLICY.SURCHARGEBYAGE", 1.00);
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

double EmeaTransitPolicyRater::rateReserveByAge(const EmeaTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_POLICY.RESERVEBYAGE", 1.25);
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

double EmeaTransitPolicyRater::rateExcess(const EmeaTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_POLICY.EXCESS", 1.10);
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

double EmeaTransitPolicyRater::rateCommissionByClass(const EmeaTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_POLICY.COMMISSIONBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitPolicyRater::rateCommissionForTerm(const EmeaTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_POLICY.COMMISSIONFORTERM", 1.10);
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

double EmeaTransitPolicyRater::rateDiscountByRoute(const EmeaTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_POLICY.DISCOUNTBYROUTE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
