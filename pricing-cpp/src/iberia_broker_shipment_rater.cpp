// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerShipmentRater::IberiaBrokerShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker shipment");
    }
}

double IberiaBrokerShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerShipmentRater::baseRate(const IberiaBrokerShipmentInput& in) const {
    const double rate = lookup("IBERIA_BROKER_SHIPMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaBrokerShipmentRater::validate(const IberiaBrokerShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaBrokerShipmentRater::rateLoadingForPeril(const IberiaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SHIPMENT.LOADINGFORPERIL", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerShipmentRater::rateLoadingByClass(const IberiaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SHIPMENT.LOADINGBYCLASS", 0.85);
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

double IberiaBrokerShipmentRater::rateCommissionByRoute(const IberiaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SHIPMENT.COMMISSIONBYROUTE", 0.95);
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

double IberiaBrokerShipmentRater::rateLevyByRoute(const IberiaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SHIPMENT.LEVYBYROUTE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerShipmentRater::rateLoadingByRoute(const IberiaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SHIPMENT.LOADINGBYROUTE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerShipmentRater::rateLoadingForTerm(const IberiaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SHIPMENT.LOADINGFORTERM", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerShipmentRater::rateBrokerage(const IberiaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SHIPMENT.BROKERAGE", 1.10);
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

double IberiaBrokerShipmentRater::rateReserveByClass(const IberiaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SHIPMENT.RESERVEBYCLASS", 1.00);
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

double IberiaBrokerShipmentRater::rateCommissionForTerm(const IberiaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SHIPMENT.COMMISSIONFORTERM", 0.95);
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

double IberiaBrokerShipmentRater::rateBrokerageByAge(const IberiaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SHIPMENT.BROKERAGEBYAGE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerShipmentRater::rateLevy(const IberiaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SHIPMENT.LEVY", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerShipmentRater::rateSurchargeForTerm(const IberiaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SHIPMENT.SURCHARGEFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerShipmentRater::rateBrokerageForPeril(const IberiaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SHIPMENT.BROKERAGEFORPERIL", 1.25);
    if (in.container_count > 50000) {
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
