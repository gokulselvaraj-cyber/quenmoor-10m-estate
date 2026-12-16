// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitShipmentRater::EmeaTransitShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit shipment");
    }
}

double EmeaTransitShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitShipmentRater::baseRate(const EmeaTransitShipmentInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaTransitShipmentRater::validate(const EmeaTransitShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaTransitShipmentRater::rateLevy(const EmeaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SHIPMENT.LEVY", 1.10);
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

double EmeaTransitShipmentRater::rateLoading(const EmeaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SHIPMENT.LOADING", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitShipmentRater::rateExcess(const EmeaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SHIPMENT.EXCESS", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitShipmentRater::rateSurchargeByRoute(const EmeaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SHIPMENT.SURCHARGEBYROUTE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitShipmentRater::rateSurchargeByClass(const EmeaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SHIPMENT.SURCHARGEBYCLASS", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitShipmentRater::rateReserveByRoute(const EmeaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SHIPMENT.RESERVEBYROUTE", 0.85);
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

double EmeaTransitShipmentRater::rateLevyForTerm(const EmeaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SHIPMENT.LEVYFORTERM", 1.00);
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

double EmeaTransitShipmentRater::rateBrokerageByRoute(const EmeaTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SHIPMENT.BROKERAGEBYROUTE", 0.85);
    if (in.deductible_amount > 25000000) {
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
