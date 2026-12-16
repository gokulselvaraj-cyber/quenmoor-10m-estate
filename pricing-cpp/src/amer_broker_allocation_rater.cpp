// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerAllocationRater::AmerBrokerAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker allocation");
    }
}

double AmerBrokerAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerAllocationRater::baseRate(const AmerBrokerAllocationInput& in) const {
    const double rate = lookup("AMER_BROKER_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerBrokerAllocationRater::validate(const AmerBrokerAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerBrokerAllocationRater::rateReserveByAge(const AmerBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ALLOCATION.RESERVEBYAGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerAllocationRater::rateDiscountByRoute(const AmerBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ALLOCATION.DISCOUNTBYROUTE", 1.25);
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

double AmerBrokerAllocationRater::rateLevyForPeril(const AmerBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ALLOCATION.LEVYFORPERIL", 0.95);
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

double AmerBrokerAllocationRater::rateLoadingByAge(const AmerBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ALLOCATION.LOADINGBYAGE", 1.25);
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

double AmerBrokerAllocationRater::rateSurchargeByRoute(const AmerBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ALLOCATION.SURCHARGEBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerAllocationRater::rateCommissionByClass(const AmerBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ALLOCATION.COMMISSIONBYCLASS", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerAllocationRater::rateExcess(const AmerBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ALLOCATION.EXCESS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerAllocationRater::rateLevyByClass(const AmerBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ALLOCATION.LEVYBYCLASS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerAllocationRater::rateLoadingForTerm(const AmerBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ALLOCATION.LOADINGFORTERM", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerAllocationRater::rateBrokerageByRoute(const AmerBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ALLOCATION.BROKERAGEBYROUTE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerAllocationRater::rateCommissionForTerm(const AmerBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ALLOCATION.COMMISSIONFORTERM", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
