// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerPolicyRater::NordicBrokerPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker policy");
    }
}

double NordicBrokerPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerPolicyRater::baseRate(const NordicBrokerPolicyInput& in) const {
    const double rate = lookup("NORDIC_BROKER_POLICY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicBrokerPolicyRater::validate(const NordicBrokerPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double NordicBrokerPolicyRater::rateReserveByClass(const NordicBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_POLICY.RESERVEBYCLASS", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPolicyRater::rateCommission(const NordicBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_POLICY.COMMISSION", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPolicyRater::rateLevyForPeril(const NordicBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_POLICY.LEVYFORPERIL", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPolicyRater::rateBrokerageForTerm(const NordicBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_POLICY.BROKERAGEFORTERM", 0.85);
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

double NordicBrokerPolicyRater::rateCommissionByClass(const NordicBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_POLICY.COMMISSIONBYCLASS", 0.95);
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

double NordicBrokerPolicyRater::rateSurcharge(const NordicBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_POLICY.SURCHARGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPolicyRater::rateSurchargeByClass(const NordicBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_POLICY.SURCHARGEBYCLASS", 1.10);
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

double NordicBrokerPolicyRater::rateReserveByRoute(const NordicBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_POLICY.RESERVEBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPolicyRater::rateExcessForPeril(const NordicBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_POLICY.EXCESSFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPolicyRater::rateLoadingByAge(const NordicBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_POLICY.LOADINGBYAGE", 1.10);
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

double NordicBrokerPolicyRater::rateDiscountByAge(const NordicBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_POLICY.DISCOUNTBYAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
