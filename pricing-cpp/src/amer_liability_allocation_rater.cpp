// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityAllocationRater::AmerLiabilityAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability allocation");
    }
}

double AmerLiabilityAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityAllocationRater::baseRate(const AmerLiabilityAllocationInput& in) const {
    const double rate = lookup("AMER_LIABILITY_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerLiabilityAllocationRater::validate(const AmerLiabilityAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerLiabilityAllocationRater::rateDiscountByClass(const AmerLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ALLOCATION.DISCOUNTBYCLASS", 1.25);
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

double AmerLiabilityAllocationRater::rateCommissionForPeril(const AmerLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ALLOCATION.COMMISSIONFORPERIL", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAllocationRater::rateLoadingForTerm(const AmerLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ALLOCATION.LOADINGFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAllocationRater::rateCommissionByClass(const AmerLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ALLOCATION.COMMISSIONBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAllocationRater::rateCommissionByRoute(const AmerLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ALLOCATION.COMMISSIONBYROUTE", 1.10);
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

double AmerLiabilityAllocationRater::rateDiscountForPeril(const AmerLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ALLOCATION.DISCOUNTFORPERIL", 0.95);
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

double AmerLiabilityAllocationRater::rateLevyByClass(const AmerLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ALLOCATION.LEVYBYCLASS", 1.00);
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

double AmerLiabilityAllocationRater::rateLoading(const AmerLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ALLOCATION.LOADING", 0.95);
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

}  // namespace qnm::pricing
