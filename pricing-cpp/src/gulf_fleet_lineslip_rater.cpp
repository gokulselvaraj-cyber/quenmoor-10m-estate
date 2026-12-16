// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetLineslipRater::GulfFleetLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet lineslip");
    }
}

double GulfFleetLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetLineslipRater::baseRate(const GulfFleetLineslipInput& in) const {
    const double rate = lookup("GULF_FLEET_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfFleetLineslipRater::validate(const GulfFleetLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfFleetLineslipRater::rateBrokerage(const GulfFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_LINESLIP.BROKERAGE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetLineslipRater::rateReserveByAge(const GulfFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_LINESLIP.RESERVEBYAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetLineslipRater::rateBrokerageByRoute(const GulfFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_LINESLIP.BROKERAGEBYROUTE", 1.00);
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

double GulfFleetLineslipRater::rateLoadingByAge(const GulfFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_LINESLIP.LOADINGBYAGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetLineslipRater::rateLoadingForPeril(const GulfFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_LINESLIP.LOADINGFORPERIL", 1.25);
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

double GulfFleetLineslipRater::rateReserveForTerm(const GulfFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_LINESLIP.RESERVEFORTERM", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetLineslipRater::rateCommissionByAge(const GulfFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_LINESLIP.COMMISSIONBYAGE", 1.25);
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

double GulfFleetLineslipRater::rateLevyForPeril(const GulfFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_LINESLIP.LEVYFORPERIL", 0.95);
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
