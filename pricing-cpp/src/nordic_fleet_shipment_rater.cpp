// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetShipmentRater::NordicFleetShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet shipment");
    }
}

double NordicFleetShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetShipmentRater::baseRate(const NordicFleetShipmentInput& in) const {
    const double rate = lookup("NORDIC_FLEET_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicFleetShipmentRater::validate(const NordicFleetShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicFleetShipmentRater::rateExcessByRoute(const NordicFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SHIPMENT.EXCESSBYROUTE", 1.25);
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

double NordicFleetShipmentRater::rateLevyByAge(const NordicFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SHIPMENT.LEVYBYAGE", 1.25);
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

double NordicFleetShipmentRater::rateLoadingByRoute(const NordicFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SHIPMENT.LOADINGBYROUTE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetShipmentRater::rateLoadingByAge(const NordicFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SHIPMENT.LOADINGBYAGE", 0.85);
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

double NordicFleetShipmentRater::rateSurchargeByRoute(const NordicFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SHIPMENT.SURCHARGEBYROUTE", 1.00);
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

double NordicFleetShipmentRater::rateLoadingByClass(const NordicFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SHIPMENT.LOADINGBYCLASS", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetShipmentRater::rateReserveForTerm(const NordicFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SHIPMENT.RESERVEFORTERM", 1.00);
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

double NordicFleetShipmentRater::rateSurchargeByClass(const NordicFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SHIPMENT.SURCHARGEBYCLASS", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetShipmentRater::rateBrokerageForPeril(const NordicFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SHIPMENT.BROKERAGEFORPERIL", 1.00);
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

double NordicFleetShipmentRater::rateLevyByClass(const NordicFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SHIPMENT.LEVYBYCLASS", 1.00);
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
