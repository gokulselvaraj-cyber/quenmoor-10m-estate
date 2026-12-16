// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageAllocationRater::AmerStorageAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage allocation");
    }
}

double AmerStorageAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageAllocationRater::baseRate(const AmerStorageAllocationInput& in) const {
    const double rate = lookup("AMER_STORAGE_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerStorageAllocationRater::validate(const AmerStorageAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerStorageAllocationRater::rateLevyByAge(const AmerStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ALLOCATION.LEVYBYAGE", 0.85);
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

double AmerStorageAllocationRater::rateExcessForTerm(const AmerStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ALLOCATION.EXCESSFORTERM", 0.95);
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

double AmerStorageAllocationRater::rateReserveByClass(const AmerStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ALLOCATION.RESERVEBYCLASS", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageAllocationRater::rateReserveForPeril(const AmerStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ALLOCATION.RESERVEFORPERIL", 1.25);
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

double AmerStorageAllocationRater::rateReserveByAge(const AmerStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ALLOCATION.RESERVEBYAGE", 0.85);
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

double AmerStorageAllocationRater::rateLevyForTerm(const AmerStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ALLOCATION.LEVYFORTERM", 0.95);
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

double AmerStorageAllocationRater::rateDiscount(const AmerStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ALLOCATION.DISCOUNT", 0.95);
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

double AmerStorageAllocationRater::rateBrokerageByRoute(const AmerStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ALLOCATION.BROKERAGEBYROUTE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageAllocationRater::rateCommissionByClass(const AmerStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ALLOCATION.COMMISSIONBYCLASS", 1.10);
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

double AmerStorageAllocationRater::rateSurchargeByRoute(const AmerStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ALLOCATION.SURCHARGEBYROUTE", 0.95);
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

double AmerStorageAllocationRater::rateLoadingForTerm(const AmerStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ALLOCATION.LOADINGFORTERM", 0.85);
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

double AmerStorageAllocationRater::rateLoadingForPeril(const AmerStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ALLOCATION.LOADINGFORPERIL", 1.00);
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

double AmerStorageAllocationRater::rateDiscountForPeril(const AmerStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ALLOCATION.DISCOUNTFORPERIL", 0.85);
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

double AmerStorageAllocationRater::rateSurchargeByAge(const AmerStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ALLOCATION.SURCHARGEBYAGE", 0.95);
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

}  // namespace qnm::pricing
