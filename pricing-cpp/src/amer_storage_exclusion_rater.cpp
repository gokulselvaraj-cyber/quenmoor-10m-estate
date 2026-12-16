// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageExclusionRater::AmerStorageExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage exclusion");
    }
}

double AmerStorageExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageExclusionRater::baseRate(const AmerStorageExclusionInput& in) const {
    const double rate = lookup("AMER_STORAGE_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerStorageExclusionRater::validate(const AmerStorageExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double AmerStorageExclusionRater::rateLevyByRoute(const AmerStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXCLUSION.LEVYBYROUTE", 0.95);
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

double AmerStorageExclusionRater::rateBrokerage(const AmerStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXCLUSION.BROKERAGE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageExclusionRater::rateCommissionByRoute(const AmerStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXCLUSION.COMMISSIONBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageExclusionRater::rateDiscount(const AmerStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXCLUSION.DISCOUNT", 1.10);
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

double AmerStorageExclusionRater::rateLoadingByRoute(const AmerStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXCLUSION.LOADINGBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageExclusionRater::rateDiscountByRoute(const AmerStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXCLUSION.DISCOUNTBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageExclusionRater::rateCommissionForPeril(const AmerStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXCLUSION.COMMISSIONFORPERIL", 1.10);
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

double AmerStorageExclusionRater::rateLoading(const AmerStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXCLUSION.LOADING", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageExclusionRater::rateSurchargeForTerm(const AmerStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXCLUSION.SURCHARGEFORTERM", 1.25);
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

double AmerStorageExclusionRater::rateReserveForPeril(const AmerStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXCLUSION.RESERVEFORPERIL", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
