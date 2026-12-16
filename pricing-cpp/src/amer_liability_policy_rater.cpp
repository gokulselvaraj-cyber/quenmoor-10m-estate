// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityPolicyRater::AmerLiabilityPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability policy");
    }
}

double AmerLiabilityPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityPolicyRater::baseRate(const AmerLiabilityPolicyInput& in) const {
    const double rate = lookup("AMER_LIABILITY_POLICY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerLiabilityPolicyRater::validate(const AmerLiabilityPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerLiabilityPolicyRater::rateExcessByAge(const AmerLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_POLICY.EXCESSBYAGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPolicyRater::rateCommission(const AmerLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_POLICY.COMMISSION", 0.85);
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

double AmerLiabilityPolicyRater::rateCommissionByAge(const AmerLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_POLICY.COMMISSIONBYAGE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPolicyRater::rateReserveForTerm(const AmerLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_POLICY.RESERVEFORTERM", 1.10);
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

double AmerLiabilityPolicyRater::rateReserveByAge(const AmerLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_POLICY.RESERVEBYAGE", 0.85);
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

double AmerLiabilityPolicyRater::rateExcessForTerm(const AmerLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_POLICY.EXCESSFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPolicyRater::rateDiscountByRoute(const AmerLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_POLICY.DISCOUNTBYROUTE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPolicyRater::rateDiscountByAge(const AmerLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_POLICY.DISCOUNTBYAGE", 0.95);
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

double AmerLiabilityPolicyRater::rateDiscount(const AmerLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_POLICY.DISCOUNT", 1.10);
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
