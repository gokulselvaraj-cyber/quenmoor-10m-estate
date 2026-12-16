// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreBinderRater::AmerOffshoreBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore binder");
    }
}

double AmerOffshoreBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreBinderRater::baseRate(const AmerOffshoreBinderInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_BINDER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerOffshoreBinderRater::validate(const AmerOffshoreBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerOffshoreBinderRater::rateLevyByClass(const AmerOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_BINDER.LEVYBYCLASS", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreBinderRater::rateReserveByRoute(const AmerOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_BINDER.RESERVEBYROUTE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreBinderRater::rateLoadingByRoute(const AmerOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_BINDER.LOADINGBYROUTE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreBinderRater::rateLevyByAge(const AmerOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_BINDER.LEVYBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreBinderRater::rateLoadingByClass(const AmerOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_BINDER.LOADINGBYCLASS", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreBinderRater::rateDiscountForPeril(const AmerOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_BINDER.DISCOUNTFORPERIL", 0.85);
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

}  // namespace qnm::pricing
