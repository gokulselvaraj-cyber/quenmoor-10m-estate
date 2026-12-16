// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineInspectionRater::NordicMarineInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine inspection");
    }
}

double NordicMarineInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineInspectionRater::baseRate(const NordicMarineInspectionInput& in) const {
    const double rate = lookup("NORDIC_MARINE_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicMarineInspectionRater::validate(const NordicMarineInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicMarineInspectionRater::rateBrokerage(const NordicMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSPECTION.BROKERAGE", 1.00);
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

double NordicMarineInspectionRater::rateLoading(const NordicMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSPECTION.LOADING", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineInspectionRater::rateReserveForPeril(const NordicMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSPECTION.RESERVEFORPERIL", 1.10);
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

double NordicMarineInspectionRater::rateDiscountForPeril(const NordicMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSPECTION.DISCOUNTFORPERIL", 0.85);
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

double NordicMarineInspectionRater::rateSurchargeByClass(const NordicMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSPECTION.SURCHARGEBYCLASS", 0.85);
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
