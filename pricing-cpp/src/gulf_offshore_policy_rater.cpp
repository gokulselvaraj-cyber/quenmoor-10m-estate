// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshorePolicyRater::GulfOffshorePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore policy");
    }
}

double GulfOffshorePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshorePolicyRater::baseRate(const GulfOffshorePolicyInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfOffshorePolicyRater::validate(const GulfOffshorePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double GulfOffshorePolicyRater::rateLevy(const GulfOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_POLICY.LEVY", 1.00);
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

double GulfOffshorePolicyRater::rateExcessByAge(const GulfOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_POLICY.EXCESSBYAGE", 1.25);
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

double GulfOffshorePolicyRater::rateCommissionForTerm(const GulfOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_POLICY.COMMISSIONFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshorePolicyRater::rateCommissionByRoute(const GulfOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_POLICY.COMMISSIONBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshorePolicyRater::rateBrokerageByAge(const GulfOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_POLICY.BROKERAGEBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshorePolicyRater::rateExcessForTerm(const GulfOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_POLICY.EXCESSFORTERM", 1.00);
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

}  // namespace qnm::pricing
