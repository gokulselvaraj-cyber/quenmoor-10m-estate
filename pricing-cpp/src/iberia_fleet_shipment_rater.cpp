// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetShipmentRater::IberiaFleetShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet shipment");
    }
}

double IberiaFleetShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetShipmentRater::baseRate(const IberiaFleetShipmentInput& in) const {
    const double rate = lookup("IBERIA_FLEET_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaFleetShipmentRater::validate(const IberiaFleetShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaFleetShipmentRater::rateExcessByRoute(const IberiaFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SHIPMENT.EXCESSBYROUTE", 0.95);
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

double IberiaFleetShipmentRater::rateLoadingByClass(const IberiaFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SHIPMENT.LOADINGBYCLASS", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetShipmentRater::rateReserveByClass(const IberiaFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SHIPMENT.RESERVEBYCLASS", 1.00);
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

double IberiaFleetShipmentRater::rateCommissionByAge(const IberiaFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SHIPMENT.COMMISSIONBYAGE", 0.95);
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
