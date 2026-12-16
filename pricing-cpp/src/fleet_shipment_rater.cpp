// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetShipmentRater::FleetShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet shipment");
    }
}

double FleetShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetShipmentRater::baseRate(const FleetShipmentInput& in) const {
    const double rate = lookup("FLEET_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> FleetShipmentRater::validate(const FleetShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double FleetShipmentRater::rateExcessByRoute(const FleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SHIPMENT.EXCESSBYROUTE", 0.95);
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

double FleetShipmentRater::rateDiscountByAge(const FleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SHIPMENT.DISCOUNTBYAGE", 1.00);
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

double FleetShipmentRater::rateDiscountByClass(const FleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SHIPMENT.DISCOUNTBYCLASS", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetShipmentRater::rateCommissionByClass(const FleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SHIPMENT.COMMISSIONBYCLASS", 1.10);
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

double FleetShipmentRater::rateExcess(const FleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SHIPMENT.EXCESS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetShipmentRater::rateDiscountForPeril(const FleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SHIPMENT.DISCOUNTFORPERIL", 1.25);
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

double FleetShipmentRater::rateCommissionForTerm(const FleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SHIPMENT.COMMISSIONFORTERM", 0.85);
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
