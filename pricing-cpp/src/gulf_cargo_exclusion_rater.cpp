// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoExclusionRater::GulfCargoExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo exclusion");
    }
}

double GulfCargoExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoExclusionRater::baseRate(const GulfCargoExclusionInput& in) const {
    const double rate = lookup("GULF_CARGO_EXCLUSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfCargoExclusionRater::validate(const GulfCargoExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double GulfCargoExclusionRater::rateSurchargeByClass(const GulfCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXCLUSION.SURCHARGEBYCLASS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoExclusionRater::rateReserveByRoute(const GulfCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXCLUSION.RESERVEBYROUTE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoExclusionRater::rateReserveByAge(const GulfCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXCLUSION.RESERVEBYAGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoExclusionRater::rateCommissionForTerm(const GulfCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXCLUSION.COMMISSIONFORTERM", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoExclusionRater::rateSurchargeForPeril(const GulfCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXCLUSION.SURCHARGEFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
