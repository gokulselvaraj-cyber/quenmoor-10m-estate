// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetAllocationRater::AmerFleetAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet allocation");
    }
}

double AmerFleetAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetAllocationRater::baseRate(const AmerFleetAllocationInput& in) const {
    const double rate = lookup("AMER_FLEET_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerFleetAllocationRater::validate(const AmerFleetAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerFleetAllocationRater::rateBrokerageForTerm(const AmerFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ALLOCATION.BROKERAGEFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetAllocationRater::rateSurchargeByClass(const AmerFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ALLOCATION.SURCHARGEBYCLASS", 1.25);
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

double AmerFleetAllocationRater::rateBrokerageForPeril(const AmerFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ALLOCATION.BROKERAGEFORPERIL", 1.10);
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

double AmerFleetAllocationRater::rateDiscountByAge(const AmerFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ALLOCATION.DISCOUNTBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetAllocationRater::rateReserveForPeril(const AmerFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ALLOCATION.RESERVEFORPERIL", 1.00);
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

double AmerFleetAllocationRater::rateSurcharge(const AmerFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ALLOCATION.SURCHARGE", 0.95);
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

double AmerFleetAllocationRater::rateLoadingByAge(const AmerFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ALLOCATION.LOADINGBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
