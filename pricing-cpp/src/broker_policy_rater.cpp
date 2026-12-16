// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerPolicyRater::BrokerPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker policy");
    }
}

double BrokerPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerPolicyRater::baseRate(const BrokerPolicyInput& in) const {
    const double rate = lookup("BROKER_POLICY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> BrokerPolicyRater::validate(const BrokerPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double BrokerPolicyRater::rateDiscountByClass(const BrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_POLICY.DISCOUNTBYCLASS", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPolicyRater::rateReserve(const BrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_POLICY.RESERVE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPolicyRater::rateLoadingByRoute(const BrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_POLICY.LOADINGBYROUTE", 0.95);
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

double BrokerPolicyRater::rateLevyForPeril(const BrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_POLICY.LEVYFORPERIL", 0.95);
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

double BrokerPolicyRater::rateExcessByAge(const BrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_POLICY.EXCESSBYAGE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPolicyRater::rateSurchargeForPeril(const BrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_POLICY.SURCHARGEFORPERIL", 0.95);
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

double BrokerPolicyRater::rateBrokerageByRoute(const BrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_POLICY.BROKERAGEBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPolicyRater::rateDiscountForTerm(const BrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_POLICY.DISCOUNTFORTERM", 1.25);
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

}  // namespace qnm::pricing
