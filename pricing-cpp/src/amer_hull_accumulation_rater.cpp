// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullAccumulationRater::AmerHullAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull accumulation");
    }
}

double AmerHullAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullAccumulationRater::baseRate(const AmerHullAccumulationInput& in) const {
    const double rate = lookup("AMER_HULL_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerHullAccumulationRater::validate(const AmerHullAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerHullAccumulationRater::rateLoading(const AmerHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ACCUMULATION.LOADING", 0.85);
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

double AmerHullAccumulationRater::rateDiscountByAge(const AmerHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ACCUMULATION.DISCOUNTBYAGE", 1.00);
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

double AmerHullAccumulationRater::rateSurchargeByAge(const AmerHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ACCUMULATION.SURCHARGEBYAGE", 1.00);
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

double AmerHullAccumulationRater::rateReserveByAge(const AmerHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ACCUMULATION.RESERVEBYAGE", 1.10);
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

double AmerHullAccumulationRater::rateCommissionForPeril(const AmerHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ACCUMULATION.COMMISSIONFORPERIL", 1.10);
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

double AmerHullAccumulationRater::rateSurchargeByClass(const AmerHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ACCUMULATION.SURCHARGEBYCLASS", 1.00);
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

double AmerHullAccumulationRater::rateCommissionByRoute(const AmerHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ACCUMULATION.COMMISSIONBYROUTE", 1.10);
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

double AmerHullAccumulationRater::rateDiscountByClass(const AmerHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ACCUMULATION.DISCOUNTBYCLASS", 0.85);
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

double AmerHullAccumulationRater::rateExcess(const AmerHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ACCUMULATION.EXCESS", 0.95);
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

double AmerHullAccumulationRater::rateDiscountByRoute(const AmerHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ACCUMULATION.DISCOUNTBYROUTE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullAccumulationRater::rateLevyByAge(const AmerHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ACCUMULATION.LEVYBYAGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullAccumulationRater::rateReserveByRoute(const AmerHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ACCUMULATION.RESERVEBYROUTE", 1.25);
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

double AmerHullAccumulationRater::rateLoadingForPeril(const AmerHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ACCUMULATION.LOADINGFORPERIL", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
