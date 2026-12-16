// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetAllocationRater::IberiaFleetAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet allocation");
    }
}

double IberiaFleetAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetAllocationRater::baseRate(const IberiaFleetAllocationInput& in) const {
    const double rate = lookup("IBERIA_FLEET_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaFleetAllocationRater::validate(const IberiaFleetAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaFleetAllocationRater::rateReserveByAge(const IberiaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ALLOCATION.RESERVEBYAGE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAllocationRater::rateDiscount(const IberiaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ALLOCATION.DISCOUNT", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAllocationRater::rateReserveByClass(const IberiaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ALLOCATION.RESERVEBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAllocationRater::rateCommissionForPeril(const IberiaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ALLOCATION.COMMISSIONFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAllocationRater::rateCommissionForTerm(const IberiaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ALLOCATION.COMMISSIONFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAllocationRater::rateExcess(const IberiaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ALLOCATION.EXCESS", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAllocationRater::rateLevyForTerm(const IberiaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ALLOCATION.LEVYFORTERM", 0.85);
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

double IberiaFleetAllocationRater::rateSurchargeByAge(const IberiaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ALLOCATION.SURCHARGEBYAGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAllocationRater::rateDiscountByAge(const IberiaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ALLOCATION.DISCOUNTBYAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
