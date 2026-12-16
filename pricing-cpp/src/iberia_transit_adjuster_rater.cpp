// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitAdjusterRater::IberiaTransitAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit adjuster");
    }
}

double IberiaTransitAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitAdjusterRater::baseRate(const IberiaTransitAdjusterInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaTransitAdjusterRater::validate(const IberiaTransitAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaTransitAdjusterRater::rateReserveByRoute(const IberiaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ADJUSTER.RESERVEBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAdjusterRater::rateCommissionForPeril(const IberiaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ADJUSTER.COMMISSIONFORPERIL", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAdjusterRater::rateExcess(const IberiaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ADJUSTER.EXCESS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAdjusterRater::rateLoadingByClass(const IberiaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ADJUSTER.LOADINGBYCLASS", 1.00);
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

double IberiaTransitAdjusterRater::rateLoadingByRoute(const IberiaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ADJUSTER.LOADINGBYROUTE", 0.85);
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

double IberiaTransitAdjusterRater::rateDiscountForTerm(const IberiaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ADJUSTER.DISCOUNTFORTERM", 0.85);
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

double IberiaTransitAdjusterRater::rateExcessForPeril(const IberiaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ADJUSTER.EXCESSFORPERIL", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAdjusterRater::rateReserveForPeril(const IberiaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ADJUSTER.RESERVEFORPERIL", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
