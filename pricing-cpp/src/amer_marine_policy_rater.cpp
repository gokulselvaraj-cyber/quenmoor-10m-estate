// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarinePolicyRater::AmerMarinePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine policy");
    }
}

double AmerMarinePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarinePolicyRater::baseRate(const AmerMarinePolicyInput& in) const {
    const double rate = lookup("AMER_MARINE_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerMarinePolicyRater::validate(const AmerMarinePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerMarinePolicyRater::rateLevyByClass(const AmerMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_POLICY.LEVYBYCLASS", 0.95);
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

double AmerMarinePolicyRater::rateReserveForPeril(const AmerMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_POLICY.RESERVEFORPERIL", 1.25);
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

double AmerMarinePolicyRater::rateCommissionByClass(const AmerMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_POLICY.COMMISSIONBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarinePolicyRater::rateLoadingForTerm(const AmerMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_POLICY.LOADINGFORTERM", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarinePolicyRater::rateReserveByAge(const AmerMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_POLICY.RESERVEBYAGE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarinePolicyRater::rateBrokerageByClass(const AmerMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_POLICY.BROKERAGEBYCLASS", 1.25);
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

double AmerMarinePolicyRater::rateBrokerageByAge(const AmerMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_POLICY.BROKERAGEBYAGE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarinePolicyRater::rateBrokerageForTerm(const AmerMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_POLICY.BROKERAGEFORTERM", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarinePolicyRater::rateCommission(const AmerMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_POLICY.COMMISSION", 0.95);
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

double AmerMarinePolicyRater::rateDiscountByAge(const AmerMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_POLICY.DISCOUNTBYAGE", 1.25);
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

double AmerMarinePolicyRater::rateBrokerageByRoute(const AmerMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_POLICY.BROKERAGEBYROUTE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarinePolicyRater::rateSurchargeByClass(const AmerMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_POLICY.SURCHARGEBYCLASS", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
