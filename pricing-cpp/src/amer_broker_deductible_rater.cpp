// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerDeductibleRater::AmerBrokerDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker deductible");
    }
}

double AmerBrokerDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerDeductibleRater::baseRate(const AmerBrokerDeductibleInput& in) const {
    const double rate = lookup("AMER_BROKER_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerBrokerDeductibleRater::validate(const AmerBrokerDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerBrokerDeductibleRater::rateDiscountForTerm(const AmerBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEDUCTIBLE.DISCOUNTFORTERM", 1.10);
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

double AmerBrokerDeductibleRater::rateLevy(const AmerBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEDUCTIBLE.LEVY", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerDeductibleRater::rateLevyForTerm(const AmerBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEDUCTIBLE.LEVYFORTERM", 0.95);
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

double AmerBrokerDeductibleRater::rateReserveForPeril(const AmerBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEDUCTIBLE.RESERVEFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerDeductibleRater::rateExcess(const AmerBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEDUCTIBLE.EXCESS", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerDeductibleRater::rateBrokerageByAge(const AmerBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEDUCTIBLE.BROKERAGEBYAGE", 1.00);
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

}  // namespace qnm::pricing
