// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetHoldRater::AmerFleetHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet hold");
    }
}

double AmerFleetHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetHoldRater::baseRate(const AmerFleetHoldInput& in) const {
    const double rate = lookup("AMER_FLEET_HOLD.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerFleetHoldRater::validate(const AmerFleetHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerFleetHoldRater::rateDiscountForTerm(const AmerFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_HOLD.DISCOUNTFORTERM", 1.25);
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

double AmerFleetHoldRater::rateBrokerageByRoute(const AmerFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_HOLD.BROKERAGEBYROUTE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetHoldRater::rateLevy(const AmerFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_HOLD.LEVY", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetHoldRater::rateCommissionByRoute(const AmerFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_HOLD.COMMISSIONBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetHoldRater::rateCommissionForTerm(const AmerFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_HOLD.COMMISSIONFORTERM", 0.95);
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

double AmerFleetHoldRater::rateReserve(const AmerFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_HOLD.RESERVE", 0.95);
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

double AmerFleetHoldRater::rateLoadingByAge(const AmerFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_HOLD.LOADINGBYAGE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetHoldRater::rateLoadingForTerm(const AmerFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_HOLD.LOADINGFORTERM", 0.85);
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

double AmerFleetHoldRater::rateBrokerage(const AmerFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_HOLD.BROKERAGE", 1.00);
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

double AmerFleetHoldRater::rateSurchargeByRoute(const AmerFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_HOLD.SURCHARGEBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetHoldRater::rateLoading(const AmerFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_HOLD.LOADING", 1.25);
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

double AmerFleetHoldRater::rateLoadingByClass(const AmerFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_HOLD.LOADINGBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetHoldRater::rateReserveForTerm(const AmerFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_HOLD.RESERVEFORTERM", 1.00);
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

}  // namespace qnm::pricing
