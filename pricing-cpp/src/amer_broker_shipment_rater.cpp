// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerShipmentRater::AmerBrokerShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker shipment");
    }
}

double AmerBrokerShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerShipmentRater::baseRate(const AmerBrokerShipmentInput& in) const {
    const double rate = lookup("AMER_BROKER_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> AmerBrokerShipmentRater::validate(const AmerBrokerShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerBrokerShipmentRater::rateLoadingByAge(const AmerBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SHIPMENT.LOADINGBYAGE", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerShipmentRater::rateCommissionForPeril(const AmerBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SHIPMENT.COMMISSIONFORPERIL", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerShipmentRater::rateExcessByRoute(const AmerBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SHIPMENT.EXCESSBYROUTE", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerShipmentRater::rateExcess(const AmerBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SHIPMENT.EXCESS", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerShipmentRater::rateDiscountForTerm(const AmerBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SHIPMENT.DISCOUNTFORTERM", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerShipmentRater::rateBrokerageForPeril(const AmerBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SHIPMENT.BROKERAGEFORPERIL", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerShipmentRater::rateLevyByAge(const AmerBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SHIPMENT.LEVYBYAGE", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
