// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoShipmentRater::IberiaCargoShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo shipment");
    }
}

double IberiaCargoShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoShipmentRater::baseRate(const IberiaCargoShipmentInput& in) const {
    const double rate = lookup("IBERIA_CARGO_SHIPMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaCargoShipmentRater::validate(const IberiaCargoShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaCargoShipmentRater::rateCommissionForPeril(const IberiaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SHIPMENT.COMMISSIONFORPERIL", 1.00);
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

double IberiaCargoShipmentRater::rateReserveForPeril(const IberiaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SHIPMENT.RESERVEFORPERIL", 0.85);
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

double IberiaCargoShipmentRater::rateDiscountByRoute(const IberiaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SHIPMENT.DISCOUNTBYROUTE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoShipmentRater::rateLevy(const IberiaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SHIPMENT.LEVY", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoShipmentRater::rateBrokerageByClass(const IberiaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SHIPMENT.BROKERAGEBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoShipmentRater::rateDiscountByClass(const IberiaCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SHIPMENT.DISCOUNTBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
