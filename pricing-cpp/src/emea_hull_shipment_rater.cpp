// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullShipmentRater::EmeaHullShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull shipment");
    }
}

double EmeaHullShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullShipmentRater::baseRate(const EmeaHullShipmentInput& in) const {
    const double rate = lookup("EMEA_HULL_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaHullShipmentRater::validate(const EmeaHullShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaHullShipmentRater::rateReserveByAge(const EmeaHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SHIPMENT.RESERVEBYAGE", 0.95);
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

double EmeaHullShipmentRater::rateBrokerageForPeril(const EmeaHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SHIPMENT.BROKERAGEFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullShipmentRater::rateExcessByClass(const EmeaHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SHIPMENT.EXCESSBYCLASS", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullShipmentRater::rateCommissionByAge(const EmeaHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SHIPMENT.COMMISSIONBYAGE", 0.95);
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

double EmeaHullShipmentRater::rateLevy(const EmeaHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SHIPMENT.LEVY", 1.10);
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

double EmeaHullShipmentRater::rateSurchargeByAge(const EmeaHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SHIPMENT.SURCHARGEBYAGE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
