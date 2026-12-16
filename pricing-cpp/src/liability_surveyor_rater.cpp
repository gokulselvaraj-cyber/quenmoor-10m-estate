// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilitySurveyorRater::LiabilitySurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability surveyor");
    }
}

double LiabilitySurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilitySurveyorRater::baseRate(const LiabilitySurveyorInput& in) const {
    const double rate = lookup("LIABILITY_SURVEYOR.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> LiabilitySurveyorRater::validate(const LiabilitySurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double LiabilitySurveyorRater::rateExcessByAge(const LiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SURVEYOR.EXCESSBYAGE", 0.95);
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

double LiabilitySurveyorRater::rateDiscountByClass(const LiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SURVEYOR.DISCOUNTBYCLASS", 0.85);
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

double LiabilitySurveyorRater::rateSurchargeByClass(const LiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SURVEYOR.SURCHARGEBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilitySurveyorRater::rateDiscountByAge(const LiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SURVEYOR.DISCOUNTBYAGE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilitySurveyorRater::rateExcessForPeril(const LiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SURVEYOR.EXCESSFORPERIL", 1.10);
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

double LiabilitySurveyorRater::rateLevyForPeril(const LiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SURVEYOR.LEVYFORPERIL", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilitySurveyorRater::rateLevyForTerm(const LiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SURVEYOR.LEVYFORTERM", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilitySurveyorRater::rateLoadingForPeril(const LiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SURVEYOR.LOADINGFORPERIL", 1.10);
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

}  // namespace qnm::pricing
