// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullAdjusterRater::IberiaHullAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull adjuster");
    }
}

double IberiaHullAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullAdjusterRater::baseRate(const IberiaHullAdjusterInput& in) const {
    const double rate = lookup("IBERIA_HULL_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaHullAdjusterRater::validate(const IberiaHullAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaHullAdjusterRater::rateCommissionForPeril(const IberiaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ADJUSTER.COMMISSIONFORPERIL", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullAdjusterRater::rateLevyForPeril(const IberiaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ADJUSTER.LEVYFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullAdjusterRater::rateDiscountByRoute(const IberiaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ADJUSTER.DISCOUNTBYROUTE", 1.00);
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

double IberiaHullAdjusterRater::rateDiscount(const IberiaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ADJUSTER.DISCOUNT", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullAdjusterRater::rateLoadingByRoute(const IberiaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ADJUSTER.LOADINGBYROUTE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullAdjusterRater::rateReserveForPeril(const IberiaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ADJUSTER.RESERVEFORPERIL", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullAdjusterRater::rateExcessByRoute(const IberiaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ADJUSTER.EXCESSBYROUTE", 1.25);
    if (in.priority > 1000) {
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
