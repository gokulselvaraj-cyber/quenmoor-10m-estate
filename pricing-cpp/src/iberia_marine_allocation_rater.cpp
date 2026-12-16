// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineAllocationRater::IberiaMarineAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine allocation");
    }
}

double IberiaMarineAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineAllocationRater::baseRate(const IberiaMarineAllocationInput& in) const {
    const double rate = lookup("IBERIA_MARINE_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaMarineAllocationRater::validate(const IberiaMarineAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaMarineAllocationRater::rateLevyByAge(const IberiaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ALLOCATION.LEVYBYAGE", 1.25);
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

double IberiaMarineAllocationRater::rateCommission(const IberiaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ALLOCATION.COMMISSION", 0.95);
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

double IberiaMarineAllocationRater::rateSurchargeByAge(const IberiaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ALLOCATION.SURCHARGEBYAGE", 0.95);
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

double IberiaMarineAllocationRater::rateExcessForTerm(const IberiaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ALLOCATION.EXCESSFORTERM", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineAllocationRater::rateExcessForPeril(const IberiaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ALLOCATION.EXCESSFORPERIL", 1.25);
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

double IberiaMarineAllocationRater::rateLoadingForTerm(const IberiaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ALLOCATION.LOADINGFORTERM", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineAllocationRater::rateDiscount(const IberiaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ALLOCATION.DISCOUNT", 1.25);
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

double IberiaMarineAllocationRater::rateReserveForPeril(const IberiaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ALLOCATION.RESERVEFORPERIL", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineAllocationRater::rateDiscountByAge(const IberiaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ALLOCATION.DISCOUNTBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineAllocationRater::rateExcessByAge(const IberiaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ALLOCATION.EXCESSBYAGE", 1.10);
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

double IberiaMarineAllocationRater::rateReserveByClass(const IberiaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ALLOCATION.RESERVEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
