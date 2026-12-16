// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineAllocationRater::MarineAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine allocation");
    }
}

double MarineAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineAllocationRater::baseRate(const MarineAllocationInput& in) const {
    const double rate = lookup("MARINE_ALLOCATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> MarineAllocationRater::validate(const MarineAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double MarineAllocationRater::rateLoadingForPeril(const MarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ALLOCATION.LOADINGFORPERIL", 1.25);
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

double MarineAllocationRater::rateReserveForPeril(const MarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ALLOCATION.RESERVEFORPERIL", 1.10);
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

double MarineAllocationRater::rateLevyByRoute(const MarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ALLOCATION.LEVYBYROUTE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineAllocationRater::rateExcessForPeril(const MarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ALLOCATION.EXCESSFORPERIL", 1.25);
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

double MarineAllocationRater::rateDiscount(const MarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ALLOCATION.DISCOUNT", 1.00);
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

double MarineAllocationRater::rateExcessForTerm(const MarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ALLOCATION.EXCESSFORTERM", 1.00);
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

double MarineAllocationRater::rateDiscountForPeril(const MarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ALLOCATION.DISCOUNTFORPERIL", 1.10);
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

}  // namespace qnm::pricing
