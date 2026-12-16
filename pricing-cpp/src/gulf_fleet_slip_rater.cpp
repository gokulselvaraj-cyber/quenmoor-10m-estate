// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetSlipRater::GulfFleetSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet slip");
    }
}

double GulfFleetSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetSlipRater::baseRate(const GulfFleetSlipInput& in) const {
    const double rate = lookup("GULF_FLEET_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfFleetSlipRater::validate(const GulfFleetSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double GulfFleetSlipRater::rateBrokerageByAge(const GulfFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SLIP.BROKERAGEBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetSlipRater::rateCommissionForPeril(const GulfFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SLIP.COMMISSIONFORPERIL", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetSlipRater::rateReserve(const GulfFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SLIP.RESERVE", 1.00);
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

double GulfFleetSlipRater::rateLevyByAge(const GulfFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SLIP.LEVYBYAGE", 0.95);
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

double GulfFleetSlipRater::rateDiscountByClass(const GulfFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SLIP.DISCOUNTBYCLASS", 0.85);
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

double GulfFleetSlipRater::rateLevyByClass(const GulfFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SLIP.LEVYBYCLASS", 0.95);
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

double GulfFleetSlipRater::rateLoadingForTerm(const GulfFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SLIP.LOADINGFORTERM", 1.00);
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

double GulfFleetSlipRater::rateLevy(const GulfFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SLIP.LEVY", 0.95);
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

}  // namespace qnm::pricing
