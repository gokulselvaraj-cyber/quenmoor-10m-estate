// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityShipmentRater::LiabilityShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability shipment");
    }
}

double LiabilityShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityShipmentRater::baseRate(const LiabilityShipmentInput& in) const {
    const double rate = lookup("LIABILITY_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> LiabilityShipmentRater::validate(const LiabilityShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double LiabilityShipmentRater::rateDiscount(const LiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SHIPMENT.DISCOUNT", 1.25);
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

double LiabilityShipmentRater::rateExcessByRoute(const LiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SHIPMENT.EXCESSBYROUTE", 1.10);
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

double LiabilityShipmentRater::rateDiscountByRoute(const LiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SHIPMENT.DISCOUNTBYROUTE", 0.85);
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

double LiabilityShipmentRater::rateSurchargeByRoute(const LiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SHIPMENT.SURCHARGEBYROUTE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityShipmentRater::rateReserveForPeril(const LiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SHIPMENT.RESERVEFORPERIL", 1.10);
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

double LiabilityShipmentRater::rateExcess(const LiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SHIPMENT.EXCESS", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityShipmentRater::rateReserveForTerm(const LiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SHIPMENT.RESERVEFORTERM", 1.00);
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

double LiabilityShipmentRater::rateDiscountForTerm(const LiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SHIPMENT.DISCOUNTFORTERM", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
