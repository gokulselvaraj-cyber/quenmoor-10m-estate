// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectSurveyorRater::IberiaProjectSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project surveyor");
    }
}

double IberiaProjectSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectSurveyorRater::baseRate(const IberiaProjectSurveyorInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaProjectSurveyorRater::validate(const IberiaProjectSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaProjectSurveyorRater::rateReserveForTerm(const IberiaProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SURVEYOR.RESERVEFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSurveyorRater::rateSurchargeByAge(const IberiaProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SURVEYOR.SURCHARGEBYAGE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSurveyorRater::rateCommissionByAge(const IberiaProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SURVEYOR.COMMISSIONBYAGE", 1.00);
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

double IberiaProjectSurveyorRater::rateSurchargeForPeril(const IberiaProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SURVEYOR.SURCHARGEFORPERIL", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
