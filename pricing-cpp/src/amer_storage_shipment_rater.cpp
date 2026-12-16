// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageShipmentRater::AmerStorageShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage shipment");
    }
}

double AmerStorageShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageShipmentRater::baseRate(const AmerStorageShipmentInput& in) const {
    const double rate = lookup("AMER_STORAGE_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerStorageShipmentRater::validate(const AmerStorageShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerStorageShipmentRater::rateCommissionForTerm(const AmerStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SHIPMENT.COMMISSIONFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageShipmentRater::rateReserveByAge(const AmerStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SHIPMENT.RESERVEBYAGE", 1.25);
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

double AmerStorageShipmentRater::rateLoadingByRoute(const AmerStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SHIPMENT.LOADINGBYROUTE", 0.85);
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

double AmerStorageShipmentRater::rateSurchargeByRoute(const AmerStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SHIPMENT.SURCHARGEBYROUTE", 1.25);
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

double AmerStorageShipmentRater::rateBrokerageByRoute(const AmerStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SHIPMENT.BROKERAGEBYROUTE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageShipmentRater::rateReserve(const AmerStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SHIPMENT.RESERVE", 0.85);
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

double AmerStorageShipmentRater::rateLevyForTerm(const AmerStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SHIPMENT.LEVYFORTERM", 0.85);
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

double AmerStorageShipmentRater::rateSurcharge(const AmerStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SHIPMENT.SURCHARGE", 0.95);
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

}  // namespace qnm::pricing
