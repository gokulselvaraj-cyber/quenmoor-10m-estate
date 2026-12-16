// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullPerilRater::IberiaHullPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull peril");
    }
}

double IberiaHullPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullPerilRater::baseRate(const IberiaHullPerilInput& in) const {
    const double rate = lookup("IBERIA_HULL_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaHullPerilRater::validate(const IberiaHullPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double IberiaHullPerilRater::rateLevyByRoute(const IberiaHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_PERIL.LEVYBYROUTE", 1.25);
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

double IberiaHullPerilRater::rateExcessByRoute(const IberiaHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_PERIL.EXCESSBYROUTE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullPerilRater::rateReserveByRoute(const IberiaHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_PERIL.RESERVEBYROUTE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullPerilRater::rateBrokerageForPeril(const IberiaHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_PERIL.BROKERAGEFORPERIL", 0.95);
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

double IberiaHullPerilRater::rateDiscountForTerm(const IberiaHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_PERIL.DISCOUNTFORTERM", 1.00);
    if (in.tax_amount > 25000000) {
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
