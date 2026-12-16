// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerPolicyRater::IberiaBrokerPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker policy");
    }
}

double IberiaBrokerPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerPolicyRater::baseRate(const IberiaBrokerPolicyInput& in) const {
    const double rate = lookup("IBERIA_BROKER_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaBrokerPolicyRater::validate(const IberiaBrokerPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaBrokerPolicyRater::rateExcess(const IberiaBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_POLICY.EXCESS", 0.85);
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

double IberiaBrokerPolicyRater::rateLevyByRoute(const IberiaBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_POLICY.LEVYBYROUTE", 0.95);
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

double IberiaBrokerPolicyRater::rateSurchargeByAge(const IberiaBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_POLICY.SURCHARGEBYAGE", 1.00);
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

double IberiaBrokerPolicyRater::rateBrokerageForPeril(const IberiaBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_POLICY.BROKERAGEFORPERIL", 1.00);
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

double IberiaBrokerPolicyRater::rateSurchargeForTerm(const IberiaBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_POLICY.SURCHARGEFORTERM", 0.85);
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

double IberiaBrokerPolicyRater::rateLoadingByRoute(const IberiaBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_POLICY.LOADINGBYROUTE", 0.85);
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

double IberiaBrokerPolicyRater::rateSurchargeByRoute(const IberiaBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_POLICY.SURCHARGEBYROUTE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerPolicyRater::rateBrokerageByClass(const IberiaBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_POLICY.BROKERAGEBYCLASS", 0.85);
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

double IberiaBrokerPolicyRater::rateExcessForPeril(const IberiaBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_POLICY.EXCESSFORPERIL", 1.10);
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

double IberiaBrokerPolicyRater::rateLoadingForPeril(const IberiaBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_POLICY.LOADINGFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
