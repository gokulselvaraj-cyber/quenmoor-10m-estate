// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityPolicyRater::IberiaLiabilityPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability policy");
    }
}

double IberiaLiabilityPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityPolicyRater::baseRate(const IberiaLiabilityPolicyInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaLiabilityPolicyRater::validate(const IberiaLiabilityPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaLiabilityPolicyRater::rateCommissionForTerm(const IberiaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_POLICY.COMMISSIONFORTERM", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPolicyRater::rateReserveByAge(const IberiaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_POLICY.RESERVEBYAGE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPolicyRater::rateBrokerageForTerm(const IberiaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_POLICY.BROKERAGEFORTERM", 1.00);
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

double IberiaLiabilityPolicyRater::rateCommissionByAge(const IberiaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_POLICY.COMMISSIONBYAGE", 1.10);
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

double IberiaLiabilityPolicyRater::rateLoading(const IberiaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_POLICY.LOADING", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPolicyRater::rateLevyByAge(const IberiaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_POLICY.LEVYBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPolicyRater::rateBrokerageByAge(const IberiaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_POLICY.BROKERAGEBYAGE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPolicyRater::rateExcessByClass(const IberiaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_POLICY.EXCESSBYCLASS", 0.95);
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

double IberiaLiabilityPolicyRater::rateLevyByRoute(const IberiaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_POLICY.LEVYBYROUTE", 0.95);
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

double IberiaLiabilityPolicyRater::rateExcessForTerm(const IberiaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_POLICY.EXCESSFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPolicyRater::rateLevyForPeril(const IberiaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_POLICY.LEVYFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPolicyRater::rateLoadingByClass(const IberiaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_POLICY.LOADINGBYCLASS", 1.00);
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

}  // namespace qnm::pricing
