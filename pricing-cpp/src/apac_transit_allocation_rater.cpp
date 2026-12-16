// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitAllocationRater::ApacTransitAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit allocation");
    }
}

double ApacTransitAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitAllocationRater::baseRate(const ApacTransitAllocationInput& in) const {
    const double rate = lookup("APAC_TRANSIT_ALLOCATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacTransitAllocationRater::validate(const ApacTransitAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacTransitAllocationRater::rateExcessForPeril(const ApacTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ALLOCATION.EXCESSFORPERIL", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAllocationRater::rateBrokerageByRoute(const ApacTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ALLOCATION.BROKERAGEBYROUTE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAllocationRater::rateLevyForPeril(const ApacTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ALLOCATION.LEVYFORPERIL", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAllocationRater::rateExcessByRoute(const ApacTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ALLOCATION.EXCESSBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAllocationRater::rateLoadingForPeril(const ApacTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ALLOCATION.LOADINGFORPERIL", 1.00);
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

double ApacTransitAllocationRater::rateLoadingByAge(const ApacTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ALLOCATION.LOADINGBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAllocationRater::rateBrokerage(const ApacTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ALLOCATION.BROKERAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAllocationRater::rateExcessForTerm(const ApacTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ALLOCATION.EXCESSFORTERM", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAllocationRater::rateExcessByClass(const ApacTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ALLOCATION.EXCESSBYCLASS", 1.00);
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

double ApacTransitAllocationRater::rateLoadingByClass(const ApacTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ALLOCATION.LOADINGBYCLASS", 1.10);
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

double ApacTransitAllocationRater::rateLevyForTerm(const ApacTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ALLOCATION.LEVYFORTERM", 1.25);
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

}  // namespace qnm::pricing
