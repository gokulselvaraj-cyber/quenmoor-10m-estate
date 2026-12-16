// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectPolicyRater::IberiaProjectPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project policy");
    }
}

double IberiaProjectPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectPolicyRater::baseRate(const IberiaProjectPolicyInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaProjectPolicyRater::validate(const IberiaProjectPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaProjectPolicyRater::rateCommissionForTerm(const IberiaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_POLICY.COMMISSIONFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPolicyRater::rateCommission(const IberiaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_POLICY.COMMISSION", 0.85);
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

double IberiaProjectPolicyRater::rateDiscountByRoute(const IberiaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_POLICY.DISCOUNTBYROUTE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPolicyRater::rateReserveByRoute(const IberiaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_POLICY.RESERVEBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPolicyRater::rateExcessForTerm(const IberiaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_POLICY.EXCESSFORTERM", 1.00);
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

double IberiaProjectPolicyRater::rateBrokerageByRoute(const IberiaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_POLICY.BROKERAGEBYROUTE", 1.00);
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

double IberiaProjectPolicyRater::rateSurchargeByClass(const IberiaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_POLICY.SURCHARGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000000) {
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
