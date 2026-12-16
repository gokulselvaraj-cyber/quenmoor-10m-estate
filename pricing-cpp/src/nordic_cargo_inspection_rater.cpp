// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoInspectionRater::NordicCargoInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo inspection");
    }
}

double NordicCargoInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoInspectionRater::baseRate(const NordicCargoInspectionInput& in) const {
    const double rate = lookup("NORDIC_CARGO_INSPECTION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicCargoInspectionRater::validate(const NordicCargoInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicCargoInspectionRater::rateExcess(const NordicCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSPECTION.EXCESS", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoInspectionRater::rateCommissionByRoute(const NordicCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSPECTION.COMMISSIONBYROUTE", 1.25);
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

double NordicCargoInspectionRater::rateCommission(const NordicCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSPECTION.COMMISSION", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoInspectionRater::rateSurchargeByClass(const NordicCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSPECTION.SURCHARGEBYCLASS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoInspectionRater::rateDiscountByClass(const NordicCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSPECTION.DISCOUNTBYCLASS", 0.85);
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

double NordicCargoInspectionRater::rateLevyForPeril(const NordicCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSPECTION.LEVYFORPERIL", 0.95);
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

double NordicCargoInspectionRater::rateBrokerageForPeril(const NordicCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSPECTION.BROKERAGEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
