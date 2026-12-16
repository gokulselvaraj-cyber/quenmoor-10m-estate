// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerShipmentRater::ApacBrokerShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker shipment");
    }
}

double ApacBrokerShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerShipmentRater::baseRate(const ApacBrokerShipmentInput& in) const {
    const double rate = lookup("APAC_BROKER_SHIPMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacBrokerShipmentRater::validate(const ApacBrokerShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacBrokerShipmentRater::rateDiscountByAge(const ApacBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SHIPMENT.DISCOUNTBYAGE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerShipmentRater::rateLoadingByRoute(const ApacBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SHIPMENT.LOADINGBYROUTE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerShipmentRater::rateLevyByAge(const ApacBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SHIPMENT.LEVYBYAGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerShipmentRater::rateDiscount(const ApacBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SHIPMENT.DISCOUNT", 1.00);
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

double ApacBrokerShipmentRater::rateSurchargeForPeril(const ApacBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SHIPMENT.SURCHARGEFORPERIL", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerShipmentRater::rateLevyForPeril(const ApacBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SHIPMENT.LEVYFORPERIL", 1.00);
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

double ApacBrokerShipmentRater::rateLevyByRoute(const ApacBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SHIPMENT.LEVYBYROUTE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerShipmentRater::rateDiscountByClass(const ApacBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SHIPMENT.DISCOUNTBYCLASS", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
