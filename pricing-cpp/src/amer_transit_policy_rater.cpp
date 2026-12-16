// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitPolicyRater::AmerTransitPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit policy");
    }
}

double AmerTransitPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitPolicyRater::baseRate(const AmerTransitPolicyInput& in) const {
    const double rate = lookup("AMER_TRANSIT_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerTransitPolicyRater::validate(const AmerTransitPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerTransitPolicyRater::rateLoading(const AmerTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_POLICY.LOADING", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPolicyRater::rateCommissionForPeril(const AmerTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_POLICY.COMMISSIONFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPolicyRater::rateLoadingByClass(const AmerTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_POLICY.LOADINGBYCLASS", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPolicyRater::rateExcessByAge(const AmerTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_POLICY.EXCESSBYAGE", 1.25);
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

double AmerTransitPolicyRater::rateBrokerage(const AmerTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_POLICY.BROKERAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPolicyRater::rateBrokerageForPeril(const AmerTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_POLICY.BROKERAGEFORPERIL", 0.95);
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

double AmerTransitPolicyRater::rateExcessForPeril(const AmerTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_POLICY.EXCESSFORPERIL", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPolicyRater::rateBrokerageByRoute(const AmerTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_POLICY.BROKERAGEBYROUTE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPolicyRater::rateDiscountByAge(const AmerTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_POLICY.DISCOUNTBYAGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPolicyRater::rateDiscountByClass(const AmerTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_POLICY.DISCOUNTBYCLASS", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPolicyRater::rateLevyByRoute(const AmerTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_POLICY.LEVYBYROUTE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
