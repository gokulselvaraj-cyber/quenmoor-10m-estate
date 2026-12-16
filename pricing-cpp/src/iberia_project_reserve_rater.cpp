// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectReserveRater::IberiaProjectReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project reserve");
    }
}

double IberiaProjectReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectReserveRater::baseRate(const IberiaProjectReserveInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_RESERVE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaProjectReserveRater::validate(const IberiaProjectReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaProjectReserveRater::rateLoadingForPeril(const IberiaProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RESERVE.LOADINGFORPERIL", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectReserveRater::rateReserveForTerm(const IberiaProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RESERVE.RESERVEFORTERM", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectReserveRater::rateLevyForPeril(const IberiaProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RESERVE.LEVYFORPERIL", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectReserveRater::rateLevy(const IberiaProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RESERVE.LEVY", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectReserveRater::rateReserveForPeril(const IberiaProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RESERVE.RESERVEFORPERIL", 1.25);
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

double IberiaProjectReserveRater::rateSurcharge(const IberiaProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RESERVE.SURCHARGE", 0.95);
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

double IberiaProjectReserveRater::rateLevyForTerm(const IberiaProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RESERVE.LEVYFORTERM", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
