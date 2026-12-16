// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandAllocationRater::AmerInlandAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland allocation");
    }
}

double AmerInlandAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandAllocationRater::baseRate(const AmerInlandAllocationInput& in) const {
    const double rate = lookup("AMER_INLAND_ALLOCATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerInlandAllocationRater::validate(const AmerInlandAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double AmerInlandAllocationRater::rateSurchargeByAge(const AmerInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ALLOCATION.SURCHARGEBYAGE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandAllocationRater::rateExcessForPeril(const AmerInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ALLOCATION.EXCESSFORPERIL", 0.95);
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

double AmerInlandAllocationRater::rateCommissionByAge(const AmerInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ALLOCATION.COMMISSIONBYAGE", 0.95);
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

double AmerInlandAllocationRater::rateDiscountByRoute(const AmerInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ALLOCATION.DISCOUNTBYROUTE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandAllocationRater::rateCommissionByRoute(const AmerInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ALLOCATION.COMMISSIONBYROUTE", 1.00);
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

double AmerInlandAllocationRater::rateLoading(const AmerInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ALLOCATION.LOADING", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandAllocationRater::rateSurchargeForPeril(const AmerInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ALLOCATION.SURCHARGEFORPERIL", 1.25);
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

double AmerInlandAllocationRater::rateReserveForTerm(const AmerInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ALLOCATION.RESERVEFORTERM", 1.10);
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

double AmerInlandAllocationRater::rateLoadingForTerm(const AmerInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ALLOCATION.LOADINGFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandAllocationRater::rateLevyByClass(const AmerInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ALLOCATION.LEVYBYCLASS", 0.95);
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

}  // namespace qnm::pricing
