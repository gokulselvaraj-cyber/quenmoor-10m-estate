// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullAllocationRater::GulfHullAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull allocation");
    }
}

double GulfHullAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullAllocationRater::baseRate(const GulfHullAllocationInput& in) const {
    const double rate = lookup("GULF_HULL_ALLOCATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfHullAllocationRater::validate(const GulfHullAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double GulfHullAllocationRater::rateReserveByClass(const GulfHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ALLOCATION.RESERVEBYCLASS", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAllocationRater::rateReserveByAge(const GulfHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ALLOCATION.RESERVEBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAllocationRater::rateBrokerageForPeril(const GulfHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ALLOCATION.BROKERAGEFORPERIL", 0.85);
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

double GulfHullAllocationRater::rateExcess(const GulfHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ALLOCATION.EXCESS", 1.25);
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

double GulfHullAllocationRater::rateLevyByAge(const GulfHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ALLOCATION.LEVYBYAGE", 1.25);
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

double GulfHullAllocationRater::rateExcessForTerm(const GulfHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ALLOCATION.EXCESSFORTERM", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAllocationRater::rateExcessByClass(const GulfHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ALLOCATION.EXCESSBYCLASS", 1.25);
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

double GulfHullAllocationRater::rateLoadingForPeril(const GulfHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ALLOCATION.LOADINGFORPERIL", 0.85);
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

double GulfHullAllocationRater::rateCommissionForPeril(const GulfHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ALLOCATION.COMMISSIONFORPERIL", 0.95);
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

double GulfHullAllocationRater::rateSurchargeByRoute(const GulfHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ALLOCATION.SURCHARGEBYROUTE", 0.85);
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

double GulfHullAllocationRater::rateDiscountByRoute(const GulfHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ALLOCATION.DISCOUNTBYROUTE", 1.10);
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

double GulfHullAllocationRater::rateLevyForTerm(const GulfHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ALLOCATION.LEVYFORTERM", 1.00);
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

double GulfHullAllocationRater::rateSurchargeForTerm(const GulfHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ALLOCATION.SURCHARGEFORTERM", 0.95);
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

double GulfHullAllocationRater::rateCommissionByAge(const GulfHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ALLOCATION.COMMISSIONBYAGE", 0.85);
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

}  // namespace qnm::pricing
