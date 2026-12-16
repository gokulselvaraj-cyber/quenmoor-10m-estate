// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandExposureRater::AmerInlandExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland exposure");
    }
}

double AmerInlandExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandExposureRater::baseRate(const AmerInlandExposureInput& in) const {
    const double rate = lookup("AMER_INLAND_EXPOSURE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerInlandExposureRater::validate(const AmerInlandExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double AmerInlandExposureRater::rateLevyByAge(const AmerInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXPOSURE.LEVYBYAGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExposureRater::rateDiscountByAge(const AmerInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXPOSURE.DISCOUNTBYAGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExposureRater::rateSurchargeByRoute(const AmerInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXPOSURE.SURCHARGEBYROUTE", 0.85);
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

double AmerInlandExposureRater::rateLoading(const AmerInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXPOSURE.LOADING", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExposureRater::rateLevyForPeril(const AmerInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXPOSURE.LEVYFORPERIL", 0.85);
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
