// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullPolicyRater::AmerHullPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull policy");
    }
}

double AmerHullPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullPolicyRater::baseRate(const AmerHullPolicyInput& in) const {
    const double rate = lookup("AMER_HULL_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerHullPolicyRater::validate(const AmerHullPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerHullPolicyRater::rateBrokerageByRoute(const AmerHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_POLICY.BROKERAGEBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPolicyRater::rateBrokerageForTerm(const AmerHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_POLICY.BROKERAGEFORTERM", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPolicyRater::rateLoadingForPeril(const AmerHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_POLICY.LOADINGFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPolicyRater::rateDiscount(const AmerHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_POLICY.DISCOUNT", 1.25);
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

double AmerHullPolicyRater::rateBrokerageByAge(const AmerHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_POLICY.BROKERAGEBYAGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPolicyRater::rateLevyByClass(const AmerHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_POLICY.LEVYBYCLASS", 0.95);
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

double AmerHullPolicyRater::rateCommissionByAge(const AmerHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_POLICY.COMMISSIONBYAGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPolicyRater::rateBrokerage(const AmerHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_POLICY.BROKERAGE", 0.95);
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

double AmerHullPolicyRater::rateDiscountByClass(const AmerHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_POLICY.DISCOUNTBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPolicyRater::rateDiscountForTerm(const AmerHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_POLICY.DISCOUNTFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPolicyRater::rateLevyForPeril(const AmerHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_POLICY.LEVYFORPERIL", 1.00);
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

double AmerHullPolicyRater::rateLevy(const AmerHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_POLICY.LEVY", 0.95);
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

double AmerHullPolicyRater::rateCommissionByClass(const AmerHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_POLICY.COMMISSIONBYCLASS", 1.10);
    if (in.net_amount > 1000000) {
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
