// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitAllocationRater::GulfTransitAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit allocation");
    }
}

double GulfTransitAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitAllocationRater::baseRate(const GulfTransitAllocationInput& in) const {
    const double rate = lookup("GULF_TRANSIT_ALLOCATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfTransitAllocationRater::validate(const GulfTransitAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double GulfTransitAllocationRater::rateLoadingForTerm(const GulfTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ALLOCATION.LOADINGFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAllocationRater::rateReserveByClass(const GulfTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ALLOCATION.RESERVEBYCLASS", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAllocationRater::rateLevy(const GulfTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ALLOCATION.LEVY", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAllocationRater::rateBrokerageByClass(const GulfTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ALLOCATION.BROKERAGEBYCLASS", 0.95);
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

double GulfTransitAllocationRater::rateSurchargeByClass(const GulfTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ALLOCATION.SURCHARGEBYCLASS", 1.25);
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

double GulfTransitAllocationRater::rateBrokerageForPeril(const GulfTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ALLOCATION.BROKERAGEFORPERIL", 1.00);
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

double GulfTransitAllocationRater::rateLevyForPeril(const GulfTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ALLOCATION.LEVYFORPERIL", 0.85);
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

double GulfTransitAllocationRater::rateDiscountForTerm(const GulfTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ALLOCATION.DISCOUNTFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAllocationRater::rateReserveForPeril(const GulfTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ALLOCATION.RESERVEFORPERIL", 1.25);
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

double GulfTransitAllocationRater::rateSurchargeForTerm(const GulfTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ALLOCATION.SURCHARGEFORTERM", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAllocationRater::rateBrokerageByAge(const GulfTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ALLOCATION.BROKERAGEBYAGE", 1.25);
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

double GulfTransitAllocationRater::rateLevyByRoute(const GulfTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ALLOCATION.LEVYBYROUTE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAllocationRater::rateLoading(const GulfTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ALLOCATION.LOADING", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
