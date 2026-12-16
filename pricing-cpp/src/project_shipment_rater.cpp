// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectShipmentRater::ProjectShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project shipment");
    }
}

double ProjectShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectShipmentRater::baseRate(const ProjectShipmentInput& in) const {
    const double rate = lookup("PROJECT_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ProjectShipmentRater::validate(const ProjectShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ProjectShipmentRater::rateDiscountByClass(const ProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SHIPMENT.DISCOUNTBYCLASS", 1.00);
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

double ProjectShipmentRater::rateBrokerageForPeril(const ProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SHIPMENT.BROKERAGEFORPERIL", 1.25);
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

double ProjectShipmentRater::rateLevy(const ProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SHIPMENT.LEVY", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectShipmentRater::rateCommissionForTerm(const ProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SHIPMENT.COMMISSIONFORTERM", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectShipmentRater::rateExcessForTerm(const ProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SHIPMENT.EXCESSFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectShipmentRater::rateReserveByAge(const ProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SHIPMENT.RESERVEBYAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectShipmentRater::rateSurchargeByAge(const ProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SHIPMENT.SURCHARGEBYAGE", 1.10);
    if (in.gross_weight_kg > 25000000) {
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
