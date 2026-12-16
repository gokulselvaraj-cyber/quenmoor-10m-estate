// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandPolicyRater::InlandPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland policy");
    }
}

double InlandPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandPolicyRater::baseRate(const InlandPolicyInput& in) const {
    const double rate = lookup("INLAND_POLICY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> InlandPolicyRater::validate(const InlandPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double InlandPolicyRater::rateBrokerageByAge(const InlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_POLICY.BROKERAGEBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPolicyRater::rateLevy(const InlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_POLICY.LEVY", 1.00);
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

double InlandPolicyRater::rateSurchargeByRoute(const InlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_POLICY.SURCHARGEBYROUTE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPolicyRater::rateLevyForTerm(const InlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_POLICY.LEVYFORTERM", 1.25);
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

double InlandPolicyRater::rateLoadingByClass(const InlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_POLICY.LOADINGBYCLASS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPolicyRater::rateDiscountByAge(const InlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_POLICY.DISCOUNTBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPolicyRater::rateSurchargeForPeril(const InlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_POLICY.SURCHARGEFORPERIL", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPolicyRater::rateLevyByClass(const InlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_POLICY.LEVYBYCLASS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPolicyRater::rateLoadingByAge(const InlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_POLICY.LOADINGBYAGE", 0.85);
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
