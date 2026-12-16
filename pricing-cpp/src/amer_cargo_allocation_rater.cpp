// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoAllocationRater::AmerCargoAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo allocation");
    }
}

double AmerCargoAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoAllocationRater::baseRate(const AmerCargoAllocationInput& in) const {
    const double rate = lookup("AMER_CARGO_ALLOCATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerCargoAllocationRater::validate(const AmerCargoAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerCargoAllocationRater::rateDiscountForPeril(const AmerCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ALLOCATION.DISCOUNTFORPERIL", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoAllocationRater::rateLoadingByClass(const AmerCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ALLOCATION.LOADINGBYCLASS", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoAllocationRater::rateCommissionByClass(const AmerCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ALLOCATION.COMMISSIONBYCLASS", 1.25);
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

double AmerCargoAllocationRater::rateReserveByAge(const AmerCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ALLOCATION.RESERVEBYAGE", 0.95);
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

double AmerCargoAllocationRater::rateSurchargeByAge(const AmerCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ALLOCATION.SURCHARGEBYAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoAllocationRater::rateCommissionForTerm(const AmerCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ALLOCATION.COMMISSIONFORTERM", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoAllocationRater::rateLoading(const AmerCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ALLOCATION.LOADING", 1.25);
    if (in.quantity > 25000000) {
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
