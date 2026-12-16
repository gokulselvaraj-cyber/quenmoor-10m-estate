// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerPolicyRater::AmerBrokerPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker policy");
    }
}

double AmerBrokerPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerPolicyRater::baseRate(const AmerBrokerPolicyInput& in) const {
    const double rate = lookup("AMER_BROKER_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerBrokerPolicyRater::validate(const AmerBrokerPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerBrokerPolicyRater::rateExcessByClass(const AmerBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_POLICY.EXCESSBYCLASS", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPolicyRater::rateSurchargeByRoute(const AmerBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_POLICY.SURCHARGEBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPolicyRater::rateLoadingForTerm(const AmerBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_POLICY.LOADINGFORTERM", 1.10);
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

double AmerBrokerPolicyRater::rateDiscountByClass(const AmerBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_POLICY.DISCOUNTBYCLASS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPolicyRater::rateExcessForPeril(const AmerBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_POLICY.EXCESSFORPERIL", 0.85);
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

double AmerBrokerPolicyRater::rateReserveByRoute(const AmerBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_POLICY.RESERVEBYROUTE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPolicyRater::rateReserveByAge(const AmerBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_POLICY.RESERVEBYAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPolicyRater::rateCommissionForTerm(const AmerBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_POLICY.COMMISSIONFORTERM", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPolicyRater::rateExcessForTerm(const AmerBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_POLICY.EXCESSFORTERM", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPolicyRater::rateCommissionByClass(const AmerBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_POLICY.COMMISSIONBYCLASS", 1.10);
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

double AmerBrokerPolicyRater::rateExcess(const AmerBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_POLICY.EXCESS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPolicyRater::rateSurchargeByAge(const AmerBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_POLICY.SURCHARGEBYAGE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPolicyRater::rateLevy(const AmerBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_POLICY.LEVY", 1.25);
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

double AmerBrokerPolicyRater::rateDiscountForPeril(const AmerBrokerPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_POLICY.DISCOUNTFORPERIL", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
