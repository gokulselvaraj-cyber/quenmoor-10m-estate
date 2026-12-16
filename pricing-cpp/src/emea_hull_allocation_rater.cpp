// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullAllocationRater::EmeaHullAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull allocation");
    }
}

double EmeaHullAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullAllocationRater::baseRate(const EmeaHullAllocationInput& in) const {
    const double rate = lookup("EMEA_HULL_ALLOCATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaHullAllocationRater::validate(const EmeaHullAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaHullAllocationRater::rateCommissionByClass(const EmeaHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ALLOCATION.COMMISSIONBYCLASS", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullAllocationRater::rateBrokerageForTerm(const EmeaHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ALLOCATION.BROKERAGEFORTERM", 1.25);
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

double EmeaHullAllocationRater::rateLoadingForTerm(const EmeaHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ALLOCATION.LOADINGFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullAllocationRater::rateBrokerageForPeril(const EmeaHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ALLOCATION.BROKERAGEFORPERIL", 1.10);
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

double EmeaHullAllocationRater::rateBrokerageByClass(const EmeaHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ALLOCATION.BROKERAGEBYCLASS", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullAllocationRater::rateDiscountForPeril(const EmeaHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ALLOCATION.DISCOUNTFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullAllocationRater::rateExcess(const EmeaHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ALLOCATION.EXCESS", 1.10);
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

double EmeaHullAllocationRater::rateExcessForTerm(const EmeaHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ALLOCATION.EXCESSFORTERM", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullAllocationRater::rateLevyForPeril(const EmeaHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ALLOCATION.LEVYFORPERIL", 0.85);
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

double EmeaHullAllocationRater::rateReserveByClass(const EmeaHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ALLOCATION.RESERVEBYCLASS", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
