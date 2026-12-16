// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectSettlementRater::NordicProjectSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project settlement");
    }
}

double NordicProjectSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectSettlementRater::baseRate(const NordicProjectSettlementInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_SETTLEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicProjectSettlementRater::validate(const NordicProjectSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double NordicProjectSettlementRater::rateCommissionByAge(const NordicProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SETTLEMENT.COMMISSIONBYAGE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSettlementRater::rateReserveForTerm(const NordicProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SETTLEMENT.RESERVEFORTERM", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSettlementRater::rateBrokerageByClass(const NordicProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SETTLEMENT.BROKERAGEBYCLASS", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSettlementRater::rateExcess(const NordicProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SETTLEMENT.EXCESS", 0.85);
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

double NordicProjectSettlementRater::rateBrokerageForTerm(const NordicProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SETTLEMENT.BROKERAGEFORTERM", 0.95);
    if (in.gross_weight_kg > 1000) {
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
