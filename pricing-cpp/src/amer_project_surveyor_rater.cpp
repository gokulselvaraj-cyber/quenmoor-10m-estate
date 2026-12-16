// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectSurveyorRater::AmerProjectSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project surveyor");
    }
}

double AmerProjectSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectSurveyorRater::baseRate(const AmerProjectSurveyorInput& in) const {
    const double rate = lookup("AMER_PROJECT_SURVEYOR.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerProjectSurveyorRater::validate(const AmerProjectSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerProjectSurveyorRater::rateLevyByRoute(const AmerProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SURVEYOR.LEVYBYROUTE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSurveyorRater::rateDiscountByClass(const AmerProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SURVEYOR.DISCOUNTBYCLASS", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSurveyorRater::rateLevyForPeril(const AmerProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SURVEYOR.LEVYFORPERIL", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSurveyorRater::rateExcessForPeril(const AmerProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SURVEYOR.EXCESSFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSurveyorRater::rateReserveForPeril(const AmerProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SURVEYOR.RESERVEFORPERIL", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSurveyorRater::rateDiscountByRoute(const AmerProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SURVEYOR.DISCOUNTBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSurveyorRater::rateDiscountForPeril(const AmerProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SURVEYOR.DISCOUNTFORPERIL", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSurveyorRater::rateCommission(const AmerProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SURVEYOR.COMMISSION", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
