// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineShipmentRater::NordicMarineShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine shipment");
    }
}

double NordicMarineShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineShipmentRater::baseRate(const NordicMarineShipmentInput& in) const {
    const double rate = lookup("NORDIC_MARINE_SHIPMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicMarineShipmentRater::validate(const NordicMarineShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicMarineShipmentRater::rateReserveForTerm(const NordicMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SHIPMENT.RESERVEFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineShipmentRater::rateExcessByAge(const NordicMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SHIPMENT.EXCESSBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineShipmentRater::rateLevy(const NordicMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SHIPMENT.LEVY", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineShipmentRater::rateLoadingByRoute(const NordicMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SHIPMENT.LOADINGBYROUTE", 0.95);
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

double NordicMarineShipmentRater::rateReserveForPeril(const NordicMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SHIPMENT.RESERVEFORPERIL", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineShipmentRater::rateCommissionForPeril(const NordicMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SHIPMENT.COMMISSIONFORPERIL", 0.95);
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

double NordicMarineShipmentRater::rateLevyByAge(const NordicMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SHIPMENT.LEVYBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineShipmentRater::rateCommissionByClass(const NordicMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SHIPMENT.COMMISSIONBYCLASS", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineShipmentRater::rateLevyByRoute(const NordicMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SHIPMENT.LEVYBYROUTE", 1.25);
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

double NordicMarineShipmentRater::rateLoadingByClass(const NordicMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SHIPMENT.LOADINGBYCLASS", 1.00);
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

double NordicMarineShipmentRater::rateCommission(const NordicMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SHIPMENT.COMMISSION", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineShipmentRater::rateBrokerageForPeril(const NordicMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SHIPMENT.BROKERAGEFORPERIL", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
