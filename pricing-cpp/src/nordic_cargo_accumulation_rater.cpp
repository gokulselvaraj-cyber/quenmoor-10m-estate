// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoAccumulationRater::NordicCargoAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo accumulation");
    }
}

double NordicCargoAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoAccumulationRater::baseRate(const NordicCargoAccumulationInput& in) const {
    const double rate = lookup("NORDIC_CARGO_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicCargoAccumulationRater::validate(const NordicCargoAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicCargoAccumulationRater::rateCommissionByAge(const NordicCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ACCUMULATION.COMMISSIONBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoAccumulationRater::rateExcessForPeril(const NordicCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ACCUMULATION.EXCESSFORPERIL", 1.25);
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

double NordicCargoAccumulationRater::rateReserve(const NordicCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ACCUMULATION.RESERVE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoAccumulationRater::rateBrokerageByRoute(const NordicCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ACCUMULATION.BROKERAGEBYROUTE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoAccumulationRater::rateSurcharge(const NordicCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ACCUMULATION.SURCHARGE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoAccumulationRater::rateCommissionForTerm(const NordicCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ACCUMULATION.COMMISSIONFORTERM", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoAccumulationRater::rateSurchargeByAge(const NordicCargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ACCUMULATION.SURCHARGEBYAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
