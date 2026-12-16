// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandReserveRater::GulfInlandReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland reserve");
    }
}

double GulfInlandReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandReserveRater::baseRate(const GulfInlandReserveInput& in) const {
    const double rate = lookup("GULF_INLAND_RESERVE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfInlandReserveRater::validate(const GulfInlandReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double GulfInlandReserveRater::rateLoadingByAge(const GulfInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RESERVE.LOADINGBYAGE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandReserveRater::rateReserveByClass(const GulfInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RESERVE.RESERVEBYCLASS", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandReserveRater::rateDiscountByRoute(const GulfInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RESERVE.DISCOUNTBYROUTE", 0.85);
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

double GulfInlandReserveRater::rateCommissionForPeril(const GulfInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RESERVE.COMMISSIONFORPERIL", 0.95);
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

double GulfInlandReserveRater::rateLevyByClass(const GulfInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RESERVE.LEVYBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandReserveRater::rateLoading(const GulfInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RESERVE.LOADING", 0.85);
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

double GulfInlandReserveRater::rateReserveByRoute(const GulfInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RESERVE.RESERVEBYROUTE", 1.25);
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

double GulfInlandReserveRater::rateLevyForPeril(const GulfInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RESERVE.LEVYFORPERIL", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandReserveRater::rateBrokerageByClass(const GulfInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RESERVE.BROKERAGEBYCLASS", 0.85);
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

double GulfInlandReserveRater::rateExcessForTerm(const GulfInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RESERVE.EXCESSFORTERM", 1.25);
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

double GulfInlandReserveRater::rateLevyByRoute(const GulfInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RESERVE.LEVYBYROUTE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
