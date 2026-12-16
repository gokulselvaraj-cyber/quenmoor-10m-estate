// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullCessionRater::AmerHullCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull cession");
    }
}

double AmerHullCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullCessionRater::baseRate(const AmerHullCessionInput& in) const {
    const double rate = lookup("AMER_HULL_CESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerHullCessionRater::validate(const AmerHullCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerHullCessionRater::rateLoadingByRoute(const AmerHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CESSION.LOADINGBYROUTE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCessionRater::rateExcessForPeril(const AmerHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CESSION.EXCESSFORPERIL", 1.00);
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

double AmerHullCessionRater::rateDiscountByClass(const AmerHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CESSION.DISCOUNTBYCLASS", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCessionRater::rateLevyForPeril(const AmerHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CESSION.LEVYFORPERIL", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCessionRater::rateLoadingForPeril(const AmerHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CESSION.LOADINGFORPERIL", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
