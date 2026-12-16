// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetLineslipRater::FleetLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet lineslip");
    }
}

double FleetLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetLineslipRater::baseRate(const FleetLineslipInput& in) const {
    const double rate = lookup("FLEET_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> FleetLineslipRater::validate(const FleetLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double FleetLineslipRater::rateBrokerage(const FleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LINESLIP.BROKERAGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLineslipRater::rateReserveForPeril(const FleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LINESLIP.RESERVEFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLineslipRater::rateDiscountForTerm(const FleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LINESLIP.DISCOUNTFORTERM", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLineslipRater::rateCommissionByAge(const FleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LINESLIP.COMMISSIONBYAGE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLineslipRater::rateReserveByClass(const FleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LINESLIP.RESERVEBYCLASS", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLineslipRater::rateCommissionForTerm(const FleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LINESLIP.COMMISSIONFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLineslipRater::rateExcessByRoute(const FleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LINESLIP.EXCESSBYROUTE", 1.00);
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

double FleetLineslipRater::rateDiscountByRoute(const FleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LINESLIP.DISCOUNTBYROUTE", 0.95);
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

double FleetLineslipRater::rateLevyByAge(const FleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LINESLIP.LEVYBYAGE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLineslipRater::rateLevyByClass(const FleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LINESLIP.LEVYBYCLASS", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLineslipRater::rateBrokerageByAge(const FleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LINESLIP.BROKERAGEBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
