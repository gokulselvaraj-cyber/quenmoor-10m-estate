// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageAllocationRater::StorageAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage allocation");
    }
}

double StorageAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageAllocationRater::baseRate(const StorageAllocationInput& in) const {
    const double rate = lookup("STORAGE_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> StorageAllocationRater::validate(const StorageAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double StorageAllocationRater::rateLoadingByAge(const StorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ALLOCATION.LOADINGBYAGE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAllocationRater::rateLevyByRoute(const StorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ALLOCATION.LEVYBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAllocationRater::rateSurchargeForPeril(const StorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ALLOCATION.SURCHARGEFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAllocationRater::rateReserveByClass(const StorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ALLOCATION.RESERVEBYCLASS", 1.00);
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

double StorageAllocationRater::rateReserveForTerm(const StorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ALLOCATION.RESERVEFORTERM", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAllocationRater::rateExcessByAge(const StorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ALLOCATION.EXCESSBYAGE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAllocationRater::rateDiscountForPeril(const StorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ALLOCATION.DISCOUNTFORPERIL", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAllocationRater::rateSurchargeByClass(const StorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ALLOCATION.SURCHARGEBYCLASS", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAllocationRater::rateLevyForTerm(const StorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ALLOCATION.LEVYFORTERM", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAllocationRater::rateDiscount(const StorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ALLOCATION.DISCOUNT", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAllocationRater::rateLevyByAge(const StorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ALLOCATION.LEVYBYAGE", 1.00);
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

double StorageAllocationRater::rateBrokerageByAge(const StorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ALLOCATION.BROKERAGEBYAGE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAllocationRater::rateReserveByAge(const StorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ALLOCATION.RESERVEBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAllocationRater::rateCommissionForTerm(const StorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ALLOCATION.COMMISSIONFORTERM", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
