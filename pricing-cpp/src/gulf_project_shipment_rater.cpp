// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectShipmentRater::GulfProjectShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project shipment");
    }
}

double GulfProjectShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectShipmentRater::baseRate(const GulfProjectShipmentInput& in) const {
    const double rate = lookup("GULF_PROJECT_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfProjectShipmentRater::validate(const GulfProjectShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double GulfProjectShipmentRater::rateCommission(const GulfProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_SHIPMENT.COMMISSION", 0.95);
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

double GulfProjectShipmentRater::rateBrokerageByRoute(const GulfProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_SHIPMENT.BROKERAGEBYROUTE", 1.00);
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

double GulfProjectShipmentRater::rateDiscountByRoute(const GulfProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_SHIPMENT.DISCOUNTBYROUTE", 1.25);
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

double GulfProjectShipmentRater::rateSurcharge(const GulfProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_SHIPMENT.SURCHARGE", 1.25);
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

double GulfProjectShipmentRater::rateBrokerageByClass(const GulfProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_SHIPMENT.BROKERAGEBYCLASS", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectShipmentRater::rateDiscountByAge(const GulfProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_SHIPMENT.DISCOUNTBYAGE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectShipmentRater::rateReserve(const GulfProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_SHIPMENT.RESERVE", 1.00);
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

double GulfProjectShipmentRater::rateExcessForPeril(const GulfProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_SHIPMENT.EXCESSFORPERIL", 0.95);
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

double GulfProjectShipmentRater::rateLoadingForPeril(const GulfProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_SHIPMENT.LOADINGFORPERIL", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectShipmentRater::rateLevyByRoute(const GulfProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_SHIPMENT.LEVYBYROUTE", 1.10);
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

double GulfProjectShipmentRater::rateLevyForPeril(const GulfProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_SHIPMENT.LEVYFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
