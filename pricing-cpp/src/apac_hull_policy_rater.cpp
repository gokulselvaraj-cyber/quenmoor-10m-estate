// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullPolicyRater::ApacHullPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull policy");
    }
}

double ApacHullPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullPolicyRater::baseRate(const ApacHullPolicyInput& in) const {
    const double rate = lookup("APAC_HULL_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacHullPolicyRater::validate(const ApacHullPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacHullPolicyRater::rateBrokerageForPeril(const ApacHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_POLICY.BROKERAGEFORPERIL", 0.95);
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

double ApacHullPolicyRater::rateBrokerageByClass(const ApacHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_POLICY.BROKERAGEBYCLASS", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPolicyRater::rateCommissionByClass(const ApacHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_POLICY.COMMISSIONBYCLASS", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPolicyRater::rateSurchargeByRoute(const ApacHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_POLICY.SURCHARGEBYROUTE", 0.85);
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

double ApacHullPolicyRater::rateLoading(const ApacHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_POLICY.LOADING", 1.25);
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

double ApacHullPolicyRater::rateDiscountByClass(const ApacHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_POLICY.DISCOUNTBYCLASS", 0.85);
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

double ApacHullPolicyRater::rateExcessByClass(const ApacHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_POLICY.EXCESSBYCLASS", 1.25);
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

double ApacHullPolicyRater::rateReserveForTerm(const ApacHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_POLICY.RESERVEFORTERM", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPolicyRater::rateSurcharge(const ApacHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_POLICY.SURCHARGE", 0.85);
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

double ApacHullPolicyRater::rateDiscountByRoute(const ApacHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_POLICY.DISCOUNTBYROUTE", 0.95);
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

double ApacHullPolicyRater::rateReserveForPeril(const ApacHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_POLICY.RESERVEFORPERIL", 0.95);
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

double ApacHullPolicyRater::rateLoadingForPeril(const ApacHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_POLICY.LOADINGFORPERIL", 0.85);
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

double ApacHullPolicyRater::rateDiscount(const ApacHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_POLICY.DISCOUNT", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPolicyRater::rateReserveByAge(const ApacHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_POLICY.RESERVEBYAGE", 1.25);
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

}  // namespace qnm::pricing
