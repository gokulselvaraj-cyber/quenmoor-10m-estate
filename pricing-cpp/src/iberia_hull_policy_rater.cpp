// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullPolicyRater::IberiaHullPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull policy");
    }
}

double IberiaHullPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullPolicyRater::baseRate(const IberiaHullPolicyInput& in) const {
    const double rate = lookup("IBERIA_HULL_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaHullPolicyRater::validate(const IberiaHullPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaHullPolicyRater::rateLoadingByRoute(const IberiaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_POLICY.LOADINGBYROUTE", 1.25);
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

double IberiaHullPolicyRater::rateCommissionForPeril(const IberiaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_POLICY.COMMISSIONFORPERIL", 0.95);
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

double IberiaHullPolicyRater::rateExcessByRoute(const IberiaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_POLICY.EXCESSBYROUTE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullPolicyRater::rateLevyByClass(const IberiaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_POLICY.LEVYBYCLASS", 1.10);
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

double IberiaHullPolicyRater::rateExcessForPeril(const IberiaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_POLICY.EXCESSFORPERIL", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullPolicyRater::rateExcess(const IberiaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_POLICY.EXCESS", 0.95);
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

double IberiaHullPolicyRater::rateReserveByAge(const IberiaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_POLICY.RESERVEBYAGE", 0.95);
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

double IberiaHullPolicyRater::rateExcessForTerm(const IberiaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_POLICY.EXCESSFORTERM", 0.95);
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

double IberiaHullPolicyRater::rateCommission(const IberiaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_POLICY.COMMISSION", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullPolicyRater::rateLevyByRoute(const IberiaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_POLICY.LEVYBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
