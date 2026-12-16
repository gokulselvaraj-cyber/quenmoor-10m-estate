// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineAllocationRater::AmerMarineAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine allocation");
    }
}

double AmerMarineAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineAllocationRater::baseRate(const AmerMarineAllocationInput& in) const {
    const double rate = lookup("AMER_MARINE_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerMarineAllocationRater::validate(const AmerMarineAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerMarineAllocationRater::rateExcessByAge(const AmerMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ALLOCATION.EXCESSBYAGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineAllocationRater::rateDiscountByRoute(const AmerMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ALLOCATION.DISCOUNTBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineAllocationRater::rateLoadingByClass(const AmerMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ALLOCATION.LOADINGBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineAllocationRater::rateDiscount(const AmerMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ALLOCATION.DISCOUNT", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineAllocationRater::rateDiscountByClass(const AmerMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ALLOCATION.DISCOUNTBYCLASS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineAllocationRater::rateCommissionForTerm(const AmerMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ALLOCATION.COMMISSIONFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineAllocationRater::rateLevyByRoute(const AmerMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ALLOCATION.LEVYBYROUTE", 0.85);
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

double AmerMarineAllocationRater::rateLoadingByRoute(const AmerMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ALLOCATION.LOADINGBYROUTE", 1.25);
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

}  // namespace qnm::pricing
