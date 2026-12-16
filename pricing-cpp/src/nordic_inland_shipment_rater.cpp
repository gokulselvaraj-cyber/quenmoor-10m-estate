// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandShipmentRater::NordicInlandShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland shipment");
    }
}

double NordicInlandShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandShipmentRater::baseRate(const NordicInlandShipmentInput& in) const {
    const double rate = lookup("NORDIC_INLAND_SHIPMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicInlandShipmentRater::validate(const NordicInlandShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicInlandShipmentRater::rateLevyForTerm(const NordicInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SHIPMENT.LEVYFORTERM", 1.10);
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

double NordicInlandShipmentRater::rateBrokerageByClass(const NordicInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SHIPMENT.BROKERAGEBYCLASS", 0.85);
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

double NordicInlandShipmentRater::rateExcessForPeril(const NordicInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SHIPMENT.EXCESSFORPERIL", 1.10);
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

double NordicInlandShipmentRater::rateCommissionByRoute(const NordicInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SHIPMENT.COMMISSIONBYROUTE", 0.95);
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

double NordicInlandShipmentRater::rateLevyByAge(const NordicInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SHIPMENT.LEVYBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandShipmentRater::rateDiscountByAge(const NordicInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SHIPMENT.DISCOUNTBYAGE", 1.25);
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

double NordicInlandShipmentRater::rateLoadingByClass(const NordicInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SHIPMENT.LOADINGBYCLASS", 1.00);
    if (in.rate_pct > 1000) {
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
