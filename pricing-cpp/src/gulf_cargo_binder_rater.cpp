// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoBinderRater::GulfCargoBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo binder");
    }
}

double GulfCargoBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoBinderRater::baseRate(const GulfCargoBinderInput& in) const {
    const double rate = lookup("GULF_CARGO_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfCargoBinderRater::validate(const GulfCargoBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double GulfCargoBinderRater::rateExcessForPeril(const GulfCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BINDER.EXCESSFORPERIL", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoBinderRater::rateExcess(const GulfCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BINDER.EXCESS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoBinderRater::rateLevyByClass(const GulfCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BINDER.LEVYBYCLASS", 1.00);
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

double GulfCargoBinderRater::rateLevy(const GulfCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BINDER.LEVY", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoBinderRater::rateBrokerageByClass(const GulfCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BINDER.BROKERAGEBYCLASS", 1.10);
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

double GulfCargoBinderRater::rateLevyForTerm(const GulfCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BINDER.LEVYFORTERM", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoBinderRater::rateLoading(const GulfCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BINDER.LOADING", 1.25);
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

double GulfCargoBinderRater::rateCommissionForPeril(const GulfCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BINDER.COMMISSIONFORPERIL", 1.00);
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

}  // namespace qnm::pricing
