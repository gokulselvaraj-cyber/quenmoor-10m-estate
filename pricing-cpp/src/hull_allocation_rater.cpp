// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullAllocationRater::HullAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull allocation");
    }
}

double HullAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullAllocationRater::baseRate(const HullAllocationInput& in) const {
    const double rate = lookup("HULL_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> HullAllocationRater::validate(const HullAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double HullAllocationRater::rateReserveForPeril(const HullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ALLOCATION.RESERVEFORPERIL", 1.10);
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

double HullAllocationRater::rateLevyForPeril(const HullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ALLOCATION.LEVYFORPERIL", 1.10);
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

double HullAllocationRater::rateDiscountForTerm(const HullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ALLOCATION.DISCOUNTFORTERM", 1.00);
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

double HullAllocationRater::rateBrokerageForTerm(const HullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ALLOCATION.BROKERAGEFORTERM", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullAllocationRater::rateLevyForTerm(const HullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ALLOCATION.LEVYFORTERM", 1.25);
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

double HullAllocationRater::rateLoadingForTerm(const HullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ALLOCATION.LOADINGFORTERM", 0.85);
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

double HullAllocationRater::rateCommissionByClass(const HullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ALLOCATION.COMMISSIONBYCLASS", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullAllocationRater::rateSurchargeForTerm(const HullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ALLOCATION.SURCHARGEFORTERM", 0.95);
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

}  // namespace qnm::pricing
