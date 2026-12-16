// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineRouteRater::NordicMarineRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine route");
    }
}

double NordicMarineRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineRouteRater::baseRate(const NordicMarineRouteInput& in) const {
    const double rate = lookup("NORDIC_MARINE_ROUTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicMarineRouteRater::validate(const NordicMarineRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicMarineRouteRater::rateDiscountForTerm(const NordicMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ROUTE.DISCOUNTFORTERM", 1.25);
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

double NordicMarineRouteRater::rateBrokerage(const NordicMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ROUTE.BROKERAGE", 1.10);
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

double NordicMarineRouteRater::rateBrokerageForTerm(const NordicMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ROUTE.BROKERAGEFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRouteRater::rateExcessForTerm(const NordicMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ROUTE.EXCESSFORTERM", 0.95);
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

double NordicMarineRouteRater::rateSurchargeByClass(const NordicMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ROUTE.SURCHARGEBYCLASS", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRouteRater::rateSurchargeByAge(const NordicMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ROUTE.SURCHARGEBYAGE", 0.95);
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

double NordicMarineRouteRater::rateReserveByAge(const NordicMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ROUTE.RESERVEBYAGE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRouteRater::rateLoading(const NordicMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ROUTE.LOADING", 0.95);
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

double NordicMarineRouteRater::rateDiscountByAge(const NordicMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ROUTE.DISCOUNTBYAGE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRouteRater::rateExcessByRoute(const NordicMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ROUTE.EXCESSBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRouteRater::rateCommissionByClass(const NordicMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ROUTE.COMMISSIONBYCLASS", 1.00);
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

double NordicMarineRouteRater::rateReserveForPeril(const NordicMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ROUTE.RESERVEFORPERIL", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRouteRater::rateExcessForPeril(const NordicMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ROUTE.EXCESSFORPERIL", 1.10);
    if (in.gross_amount > 50000) {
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
