// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoPolicyRater::ApacCargoPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo policy");
    }
}

double ApacCargoPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoPolicyRater::baseRate(const ApacCargoPolicyInput& in) const {
    const double rate = lookup("APAC_CARGO_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacCargoPolicyRater::validate(const ApacCargoPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacCargoPolicyRater::rateLevyForPeril(const ApacCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_POLICY.LEVYFORPERIL", 1.10);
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

double ApacCargoPolicyRater::rateReserve(const ApacCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_POLICY.RESERVE", 0.85);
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

double ApacCargoPolicyRater::rateSurchargeForTerm(const ApacCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_POLICY.SURCHARGEFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPolicyRater::rateDiscountForTerm(const ApacCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_POLICY.DISCOUNTFORTERM", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPolicyRater::rateSurchargeByRoute(const ApacCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_POLICY.SURCHARGEBYROUTE", 1.25);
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

double ApacCargoPolicyRater::rateReserveByClass(const ApacCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_POLICY.RESERVEBYCLASS", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPolicyRater::rateLevyByRoute(const ApacCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_POLICY.LEVYBYROUTE", 1.25);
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

double ApacCargoPolicyRater::rateExcessForTerm(const ApacCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_POLICY.EXCESSFORTERM", 0.85);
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

double ApacCargoPolicyRater::rateCommissionByAge(const ApacCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_POLICY.COMMISSIONBYAGE", 1.10);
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

double ApacCargoPolicyRater::rateDiscountByAge(const ApacCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_POLICY.DISCOUNTBYAGE", 1.25);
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

}  // namespace qnm::pricing
