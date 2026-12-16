// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerShipmentRater::NordicBrokerShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker shipment");
    }
}

double NordicBrokerShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerShipmentRater::baseRate(const NordicBrokerShipmentInput& in) const {
    const double rate = lookup("NORDIC_BROKER_SHIPMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicBrokerShipmentRater::validate(const NordicBrokerShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicBrokerShipmentRater::rateExcess(const NordicBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SHIPMENT.EXCESS", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerShipmentRater::rateDiscount(const NordicBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SHIPMENT.DISCOUNT", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerShipmentRater::rateLoadingByClass(const NordicBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SHIPMENT.LOADINGBYCLASS", 1.00);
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

double NordicBrokerShipmentRater::rateSurchargeByRoute(const NordicBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SHIPMENT.SURCHARGEBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerShipmentRater::rateCommissionForTerm(const NordicBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SHIPMENT.COMMISSIONFORTERM", 0.95);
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

double NordicBrokerShipmentRater::rateLoadingForPeril(const NordicBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SHIPMENT.LOADINGFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerShipmentRater::rateSurcharge(const NordicBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SHIPMENT.SURCHARGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerShipmentRater::rateBrokerageForTerm(const NordicBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SHIPMENT.BROKERAGEFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerShipmentRater::rateReserveByRoute(const NordicBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SHIPMENT.RESERVEBYROUTE", 0.95);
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

}  // namespace qnm::pricing
