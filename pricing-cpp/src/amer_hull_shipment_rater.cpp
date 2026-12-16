// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullShipmentRater::AmerHullShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull shipment");
    }
}

double AmerHullShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullShipmentRater::baseRate(const AmerHullShipmentInput& in) const {
    const double rate = lookup("AMER_HULL_SHIPMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerHullShipmentRater::validate(const AmerHullShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerHullShipmentRater::rateLoadingForPeril(const AmerHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SHIPMENT.LOADINGFORPERIL", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullShipmentRater::rateCommissionForPeril(const AmerHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SHIPMENT.COMMISSIONFORPERIL", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullShipmentRater::rateCommissionByRoute(const AmerHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SHIPMENT.COMMISSIONBYROUTE", 1.25);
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

double AmerHullShipmentRater::rateExcessForTerm(const AmerHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SHIPMENT.EXCESSFORTERM", 1.10);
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

double AmerHullShipmentRater::rateReserveByClass(const AmerHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SHIPMENT.RESERVEBYCLASS", 0.95);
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

double AmerHullShipmentRater::rateDiscountByClass(const AmerHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SHIPMENT.DISCOUNTBYCLASS", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullShipmentRater::rateDiscount(const AmerHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SHIPMENT.DISCOUNT", 0.95);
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

}  // namespace qnm::pricing
