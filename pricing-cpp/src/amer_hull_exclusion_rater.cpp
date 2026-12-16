// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullExclusionRater::AmerHullExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull exclusion");
    }
}

double AmerHullExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullExclusionRater::baseRate(const AmerHullExclusionInput& in) const {
    const double rate = lookup("AMER_HULL_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerHullExclusionRater::validate(const AmerHullExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerHullExclusionRater::rateDiscountByAge(const AmerHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCLUSION.DISCOUNTBYAGE", 1.25);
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

double AmerHullExclusionRater::rateCommissionByAge(const AmerHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCLUSION.COMMISSIONBYAGE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullExclusionRater::rateSurchargeByClass(const AmerHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCLUSION.SURCHARGEBYCLASS", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullExclusionRater::rateExcessByRoute(const AmerHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCLUSION.EXCESSBYROUTE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullExclusionRater::rateDiscount(const AmerHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCLUSION.DISCOUNT", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullExclusionRater::rateCommissionForTerm(const AmerHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCLUSION.COMMISSIONFORTERM", 1.10);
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

double AmerHullExclusionRater::rateLoadingForPeril(const AmerHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCLUSION.LOADINGFORPERIL", 1.10);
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

double AmerHullExclusionRater::rateReserveByClass(const AmerHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCLUSION.RESERVEBYCLASS", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
