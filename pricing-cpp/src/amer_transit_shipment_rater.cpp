// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitShipmentRater::AmerTransitShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit shipment");
    }
}

double AmerTransitShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitShipmentRater::baseRate(const AmerTransitShipmentInput& in) const {
    const double rate = lookup("AMER_TRANSIT_SHIPMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerTransitShipmentRater::validate(const AmerTransitShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerTransitShipmentRater::rateBrokerageForTerm(const AmerTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SHIPMENT.BROKERAGEFORTERM", 0.95);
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

double AmerTransitShipmentRater::rateExcessForPeril(const AmerTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SHIPMENT.EXCESSFORPERIL", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitShipmentRater::rateExcess(const AmerTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SHIPMENT.EXCESS", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitShipmentRater::rateLoadingByRoute(const AmerTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SHIPMENT.LOADINGBYROUTE", 0.95);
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

double AmerTransitShipmentRater::rateExcessByClass(const AmerTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SHIPMENT.EXCESSBYCLASS", 1.25);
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

double AmerTransitShipmentRater::rateLevy(const AmerTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SHIPMENT.LEVY", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitShipmentRater::rateReserveByRoute(const AmerTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SHIPMENT.RESERVEBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitShipmentRater::rateSurchargeByRoute(const AmerTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SHIPMENT.SURCHARGEBYROUTE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitShipmentRater::rateBrokerage(const AmerTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SHIPMENT.BROKERAGE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitShipmentRater::rateCommissionForTerm(const AmerTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SHIPMENT.COMMISSIONFORTERM", 0.95);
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

}  // namespace qnm::pricing
