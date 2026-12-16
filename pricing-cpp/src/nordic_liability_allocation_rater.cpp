// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityAllocationRater::NordicLiabilityAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability allocation");
    }
}

double NordicLiabilityAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityAllocationRater::baseRate(const NordicLiabilityAllocationInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicLiabilityAllocationRater::validate(const NordicLiabilityAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicLiabilityAllocationRater::rateBrokerageForPeril(const NordicLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ALLOCATION.BROKERAGEFORPERIL", 0.85);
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

double NordicLiabilityAllocationRater::rateReserveByClass(const NordicLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ALLOCATION.RESERVEBYCLASS", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAllocationRater::rateLoadingForPeril(const NordicLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ALLOCATION.LOADINGFORPERIL", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAllocationRater::rateExcessForPeril(const NordicLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ALLOCATION.EXCESSFORPERIL", 1.00);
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

double NordicLiabilityAllocationRater::rateCommissionByAge(const NordicLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ALLOCATION.COMMISSIONBYAGE", 1.00);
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

double NordicLiabilityAllocationRater::rateReserveByAge(const NordicLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ALLOCATION.RESERVEBYAGE", 0.85);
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

double NordicLiabilityAllocationRater::rateExcessByRoute(const NordicLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ALLOCATION.EXCESSBYROUTE", 1.00);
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

double NordicLiabilityAllocationRater::rateDiscountByClass(const NordicLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ALLOCATION.DISCOUNTBYCLASS", 1.10);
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

double NordicLiabilityAllocationRater::rateLoadingByRoute(const NordicLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ALLOCATION.LOADINGBYROUTE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAllocationRater::rateSurchargeForPeril(const NordicLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ALLOCATION.SURCHARGEFORPERIL", 1.25);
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

double NordicLiabilityAllocationRater::rateLoadingForTerm(const NordicLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ALLOCATION.LOADINGFORTERM", 1.10);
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

double NordicLiabilityAllocationRater::rateLoading(const NordicLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ALLOCATION.LOADING", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAllocationRater::rateCommissionForPeril(const NordicLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ALLOCATION.COMMISSIONFORPERIL", 1.25);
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

}  // namespace qnm::pricing
