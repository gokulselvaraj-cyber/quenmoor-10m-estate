// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoSurveyorRater::NordicCargoSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo surveyor");
    }
}

double NordicCargoSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoSurveyorRater::baseRate(const NordicCargoSurveyorInput& in) const {
    const double rate = lookup("NORDIC_CARGO_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicCargoSurveyorRater::validate(const NordicCargoSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicCargoSurveyorRater::rateSurchargeByClass(const NordicCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SURVEYOR.SURCHARGEBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoSurveyorRater::rateLoadingByAge(const NordicCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SURVEYOR.LOADINGBYAGE", 1.10);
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

double NordicCargoSurveyorRater::rateReserveForPeril(const NordicCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SURVEYOR.RESERVEFORPERIL", 0.95);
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

double NordicCargoSurveyorRater::rateLoadingByClass(const NordicCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SURVEYOR.LOADINGBYCLASS", 1.25);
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

double NordicCargoSurveyorRater::rateLoading(const NordicCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SURVEYOR.LOADING", 1.10);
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

double NordicCargoSurveyorRater::rateDiscountForTerm(const NordicCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SURVEYOR.DISCOUNTFORTERM", 1.25);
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

}  // namespace qnm::pricing
