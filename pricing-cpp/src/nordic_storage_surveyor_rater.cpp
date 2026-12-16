// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageSurveyorRater::NordicStorageSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage surveyor");
    }
}

double NordicStorageSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageSurveyorRater::baseRate(const NordicStorageSurveyorInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicStorageSurveyorRater::validate(const NordicStorageSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double NordicStorageSurveyorRater::rateReserveForTerm(const NordicStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SURVEYOR.RESERVEFORTERM", 1.25);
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

double NordicStorageSurveyorRater::rateLevyByClass(const NordicStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SURVEYOR.LEVYBYCLASS", 0.85);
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

double NordicStorageSurveyorRater::rateLoading(const NordicStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SURVEYOR.LOADING", 0.85);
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

double NordicStorageSurveyorRater::rateLoadingForPeril(const NordicStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SURVEYOR.LOADINGFORPERIL", 1.00);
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

double NordicStorageSurveyorRater::rateDiscountForTerm(const NordicStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SURVEYOR.DISCOUNTFORTERM", 1.00);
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

}  // namespace qnm::pricing
