// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectShipmentRater::NordicProjectShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project shipment");
    }
}

double NordicProjectShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectShipmentRater::baseRate(const NordicProjectShipmentInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicProjectShipmentRater::validate(const NordicProjectShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicProjectShipmentRater::rateReserve(const NordicProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SHIPMENT.RESERVE", 1.00);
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

double NordicProjectShipmentRater::rateLoadingForTerm(const NordicProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SHIPMENT.LOADINGFORTERM", 1.10);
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

double NordicProjectShipmentRater::rateReserveForTerm(const NordicProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SHIPMENT.RESERVEFORTERM", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectShipmentRater::rateLoadingForPeril(const NordicProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SHIPMENT.LOADINGFORPERIL", 0.85);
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

double NordicProjectShipmentRater::rateSurchargeForPeril(const NordicProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SHIPMENT.SURCHARGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectShipmentRater::rateCommission(const NordicProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SHIPMENT.COMMISSION", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectShipmentRater::rateExcessByClass(const NordicProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SHIPMENT.EXCESSBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectShipmentRater::rateReserveByClass(const NordicProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SHIPMENT.RESERVEBYCLASS", 1.00);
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

double NordicProjectShipmentRater::rateSurchargeByClass(const NordicProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SHIPMENT.SURCHARGEBYCLASS", 0.95);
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

double NordicProjectShipmentRater::rateSurchargeByRoute(const NordicProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SHIPMENT.SURCHARGEBYROUTE", 1.25);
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

double NordicProjectShipmentRater::rateCommissionForPeril(const NordicProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SHIPMENT.COMMISSIONFORPERIL", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
