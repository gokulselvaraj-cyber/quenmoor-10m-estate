// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineShipmentRater::IberiaMarineShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine shipment");
    }
}

double IberiaMarineShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineShipmentRater::baseRate(const IberiaMarineShipmentInput& in) const {
    const double rate = lookup("IBERIA_MARINE_SHIPMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaMarineShipmentRater::validate(const IberiaMarineShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaMarineShipmentRater::rateExcessByAge(const IberiaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SHIPMENT.EXCESSBYAGE", 0.95);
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

double IberiaMarineShipmentRater::rateLoadingByAge(const IberiaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SHIPMENT.LOADINGBYAGE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineShipmentRater::rateCommissionByAge(const IberiaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SHIPMENT.COMMISSIONBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineShipmentRater::rateLevy(const IberiaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SHIPMENT.LEVY", 1.00);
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

double IberiaMarineShipmentRater::rateSurcharge(const IberiaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SHIPMENT.SURCHARGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineShipmentRater::rateCommissionForPeril(const IberiaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SHIPMENT.COMMISSIONFORPERIL", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineShipmentRater::rateBrokerageByRoute(const IberiaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SHIPMENT.BROKERAGEBYROUTE", 0.85);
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

double IberiaMarineShipmentRater::rateSurchargeByAge(const IberiaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SHIPMENT.SURCHARGEBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineShipmentRater::rateLevyByRoute(const IberiaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SHIPMENT.LEVYBYROUTE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineShipmentRater::rateExcessForTerm(const IberiaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SHIPMENT.EXCESSFORTERM", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineShipmentRater::rateBrokerage(const IberiaMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SHIPMENT.BROKERAGE", 0.85);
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

}  // namespace qnm::pricing
