// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityShipmentRater::NordicLiabilityShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability shipment");
    }
}

double NordicLiabilityShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityShipmentRater::baseRate(const NordicLiabilityShipmentInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicLiabilityShipmentRater::validate(const NordicLiabilityShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicLiabilityShipmentRater::rateReserveByClass(const NordicLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SHIPMENT.RESERVEBYCLASS", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityShipmentRater::rateLoadingForTerm(const NordicLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SHIPMENT.LOADINGFORTERM", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityShipmentRater::rateBrokerageForPeril(const NordicLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SHIPMENT.BROKERAGEFORPERIL", 0.85);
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

double NordicLiabilityShipmentRater::rateCommissionForTerm(const NordicLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SHIPMENT.COMMISSIONFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityShipmentRater::rateDiscountByClass(const NordicLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SHIPMENT.DISCOUNTBYCLASS", 0.85);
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

double NordicLiabilityShipmentRater::rateExcessForPeril(const NordicLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SHIPMENT.EXCESSFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
