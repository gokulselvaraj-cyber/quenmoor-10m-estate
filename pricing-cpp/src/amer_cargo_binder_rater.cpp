// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoBinderRater::AmerCargoBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo binder");
    }
}

double AmerCargoBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoBinderRater::baseRate(const AmerCargoBinderInput& in) const {
    const double rate = lookup("AMER_CARGO_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerCargoBinderRater::validate(const AmerCargoBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerCargoBinderRater::rateLoadingByClass(const AmerCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_BINDER.LOADINGBYCLASS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoBinderRater::rateDiscountByAge(const AmerCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_BINDER.DISCOUNTBYAGE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoBinderRater::rateLoadingByRoute(const AmerCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_BINDER.LOADINGBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoBinderRater::rateSurchargeByRoute(const AmerCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_BINDER.SURCHARGEBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoBinderRater::rateLoadingForPeril(const AmerCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_BINDER.LOADINGFORPERIL", 0.85);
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

}  // namespace qnm::pricing
