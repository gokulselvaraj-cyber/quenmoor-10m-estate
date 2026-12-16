// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullPolicyRater::NordicHullPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull policy");
    }
}

double NordicHullPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullPolicyRater::baseRate(const NordicHullPolicyInput& in) const {
    const double rate = lookup("NORDIC_HULL_POLICY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicHullPolicyRater::validate(const NordicHullPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicHullPolicyRater::rateSurcharge(const NordicHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_POLICY.SURCHARGE", 0.85);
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

double NordicHullPolicyRater::rateBrokerageByRoute(const NordicHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_POLICY.BROKERAGEBYROUTE", 1.00);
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

double NordicHullPolicyRater::rateCommissionByAge(const NordicHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_POLICY.COMMISSIONBYAGE", 1.25);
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

double NordicHullPolicyRater::rateDiscountByClass(const NordicHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_POLICY.DISCOUNTBYCLASS", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPolicyRater::rateCommissionByClass(const NordicHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_POLICY.COMMISSIONBYCLASS", 0.95);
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

double NordicHullPolicyRater::rateBrokerageByAge(const NordicHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_POLICY.BROKERAGEBYAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPolicyRater::rateBrokerageForTerm(const NordicHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_POLICY.BROKERAGEFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPolicyRater::rateBrokerageByClass(const NordicHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_POLICY.BROKERAGEBYCLASS", 1.25);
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

double NordicHullPolicyRater::rateDiscountForTerm(const NordicHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_POLICY.DISCOUNTFORTERM", 1.00);
    if (in.deductible_amount > 25000000) {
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
