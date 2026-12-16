// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsurancePolicyRater::AmerReinsurancePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance policy");
    }
}

double AmerReinsurancePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsurancePolicyRater::baseRate(const AmerReinsurancePolicyInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerReinsurancePolicyRater::validate(const AmerReinsurancePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerReinsurancePolicyRater::rateCommissionByRoute(const AmerReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_POLICY.COMMISSIONBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePolicyRater::rateBrokerageForTerm(const AmerReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_POLICY.BROKERAGEFORTERM", 1.00);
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

double AmerReinsurancePolicyRater::rateSurchargeForTerm(const AmerReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_POLICY.SURCHARGEFORTERM", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePolicyRater::rateBrokerageByRoute(const AmerReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_POLICY.BROKERAGEBYROUTE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePolicyRater::rateLevyForPeril(const AmerReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_POLICY.LEVYFORPERIL", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePolicyRater::rateExcessForPeril(const AmerReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_POLICY.EXCESSFORPERIL", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePolicyRater::rateDiscountByAge(const AmerReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_POLICY.DISCOUNTBYAGE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePolicyRater::rateReserveForPeril(const AmerReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_POLICY.RESERVEFORPERIL", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePolicyRater::rateSurchargeByAge(const AmerReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_POLICY.SURCHARGEBYAGE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePolicyRater::rateBrokerageByAge(const AmerReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_POLICY.BROKERAGEBYAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePolicyRater::rateDiscountForPeril(const AmerReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_POLICY.DISCOUNTFORPERIL", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePolicyRater::rateDiscountByClass(const AmerReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_POLICY.DISCOUNTBYCLASS", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePolicyRater::rateCommissionForPeril(const AmerReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_POLICY.COMMISSIONFORPERIL", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePolicyRater::rateLoading(const AmerReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_POLICY.LOADING", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
