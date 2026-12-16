// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullShipmentRater::IberiaHullShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull shipment");
    }
}

double IberiaHullShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullShipmentRater::baseRate(const IberiaHullShipmentInput& in) const {
    const double rate = lookup("IBERIA_HULL_SHIPMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaHullShipmentRater::validate(const IberiaHullShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double IberiaHullShipmentRater::rateReserveByAge(const IberiaHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SHIPMENT.RESERVEBYAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullShipmentRater::rateDiscountByRoute(const IberiaHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SHIPMENT.DISCOUNTBYROUTE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullShipmentRater::rateBrokerageByAge(const IberiaHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SHIPMENT.BROKERAGEBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullShipmentRater::rateReserveForPeril(const IberiaHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SHIPMENT.RESERVEFORPERIL", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullShipmentRater::rateLevy(const IberiaHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SHIPMENT.LEVY", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullShipmentRater::rateDiscountByClass(const IberiaHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SHIPMENT.DISCOUNTBYCLASS", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullShipmentRater::rateSurcharge(const IberiaHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SHIPMENT.SURCHARGE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullShipmentRater::rateCommissionByClass(const IberiaHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SHIPMENT.COMMISSIONBYCLASS", 0.85);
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

}  // namespace qnm::pricing
