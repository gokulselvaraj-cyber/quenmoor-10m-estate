// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectSurveyorRater::ProjectSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project surveyor");
    }
}

double ProjectSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectSurveyorRater::baseRate(const ProjectSurveyorInput& in) const {
    const double rate = lookup("PROJECT_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ProjectSurveyorRater::validate(const ProjectSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ProjectSurveyorRater::rateBrokerage(const ProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SURVEYOR.BROKERAGE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectSurveyorRater::rateLoadingForTerm(const ProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SURVEYOR.LOADINGFORTERM", 1.10);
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

double ProjectSurveyorRater::rateExcessByAge(const ProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SURVEYOR.EXCESSBYAGE", 0.85);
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

double ProjectSurveyorRater::rateDiscountForPeril(const ProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SURVEYOR.DISCOUNTFORPERIL", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectSurveyorRater::rateExcess(const ProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SURVEYOR.EXCESS", 1.25);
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

double ProjectSurveyorRater::rateBrokerageByRoute(const ProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SURVEYOR.BROKERAGEBYROUTE", 1.25);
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

}  // namespace qnm::pricing
