// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetReserveRater::FleetReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet reserve");
    }
}

double FleetReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetReserveRater::baseRate(const FleetReserveInput& in) const {
    const double rate = lookup("FLEET_RESERVE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> FleetReserveRater::validate(const FleetReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double FleetReserveRater::rateDiscountByAge(const FleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RESERVE.DISCOUNTBYAGE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetReserveRater::rateExcessByRoute(const FleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RESERVE.EXCESSBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetReserveRater::rateSurchargeByAge(const FleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RESERVE.SURCHARGEBYAGE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetReserveRater::rateSurchargeByClass(const FleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RESERVE.SURCHARGEBYCLASS", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetReserveRater::rateLoadingByClass(const FleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RESERVE.LOADINGBYCLASS", 1.10);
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

double FleetReserveRater::rateLoadingForTerm(const FleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RESERVE.LOADINGFORTERM", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetReserveRater::rateExcessByAge(const FleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RESERVE.EXCESSBYAGE", 0.85);
    if (in.net_amount > 1000000) {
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
