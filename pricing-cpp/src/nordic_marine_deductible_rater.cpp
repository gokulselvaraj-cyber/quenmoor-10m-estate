// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineDeductibleRater::NordicMarineDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine deductible");
    }
}

double NordicMarineDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineDeductibleRater::baseRate(const NordicMarineDeductibleInput& in) const {
    const double rate = lookup("NORDIC_MARINE_DEDUCTIBLE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicMarineDeductibleRater::validate(const NordicMarineDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicMarineDeductibleRater::rateLevyByRoute(const NordicMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DEDUCTIBLE.LEVYBYROUTE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineDeductibleRater::rateExcessByAge(const NordicMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DEDUCTIBLE.EXCESSBYAGE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineDeductibleRater::rateLoadingByClass(const NordicMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DEDUCTIBLE.LOADINGBYCLASS", 0.95);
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

double NordicMarineDeductibleRater::rateDiscountByRoute(const NordicMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DEDUCTIBLE.DISCOUNTBYROUTE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineDeductibleRater::rateLevyForPeril(const NordicMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DEDUCTIBLE.LEVYFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineDeductibleRater::rateLoadingForPeril(const NordicMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DEDUCTIBLE.LOADINGFORPERIL", 1.25);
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

double NordicMarineDeductibleRater::rateLoading(const NordicMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DEDUCTIBLE.LOADING", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
