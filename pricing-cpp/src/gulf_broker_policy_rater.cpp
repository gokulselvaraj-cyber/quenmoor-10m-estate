// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerPolicyRater::GulfBrokerPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker policy");
    }
}

double GulfBrokerPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerPolicyRater::baseRate(const GulfBrokerPolicyInput& in) const {
    const double rate = lookup("GULF_BROKER_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfBrokerPolicyRater::validate(const GulfBrokerPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfBrokerPolicyRater::rateDiscount(const GulfBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_POLICY.DISCOUNT", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerPolicyRater::rateCommissionByClass(const GulfBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_POLICY.COMMISSIONBYCLASS", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerPolicyRater::rateCommission(const GulfBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_POLICY.COMMISSION", 1.25);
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

double GulfBrokerPolicyRater::rateLevy(const GulfBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_POLICY.LEVY", 1.00);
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

double GulfBrokerPolicyRater::rateBrokerageForPeril(const GulfBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_POLICY.BROKERAGEFORPERIL", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerPolicyRater::rateLoadingForPeril(const GulfBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_POLICY.LOADINGFORPERIL", 0.85);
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

double GulfBrokerPolicyRater::rateLevyByAge(const GulfBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_POLICY.LEVYBYAGE", 1.00);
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

double GulfBrokerPolicyRater::rateBrokerageForTerm(const GulfBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_POLICY.BROKERAGEFORTERM", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerPolicyRater::rateExcessForPeril(const GulfBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_POLICY.EXCESSFORPERIL", 0.85);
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

double GulfBrokerPolicyRater::rateSurchargeByRoute(const GulfBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_POLICY.SURCHARGEBYROUTE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerPolicyRater::rateLoadingByAge(const GulfBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_POLICY.LOADINGBYAGE", 1.00);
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

double GulfBrokerPolicyRater::rateDiscountByAge(const GulfBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_POLICY.DISCOUNTBYAGE", 1.00);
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

double GulfBrokerPolicyRater::rateCommissionForTerm(const GulfBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_POLICY.COMMISSIONFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerPolicyRater::rateBrokerageByClass(const GulfBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_POLICY.BROKERAGEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
