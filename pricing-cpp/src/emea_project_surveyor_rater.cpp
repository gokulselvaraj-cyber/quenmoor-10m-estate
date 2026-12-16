// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectSurveyorRater::EmeaProjectSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project surveyor");
    }
}

double EmeaProjectSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectSurveyorRater::baseRate(const EmeaProjectSurveyorInput& in) const {
    const double rate = lookup("EMEA_PROJECT_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaProjectSurveyorRater::validate(const EmeaProjectSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaProjectSurveyorRater::rateSurchargeForPeril(const EmeaProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SURVEYOR.SURCHARGEFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSurveyorRater::rateCommissionForPeril(const EmeaProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SURVEYOR.COMMISSIONFORPERIL", 1.00);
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

double EmeaProjectSurveyorRater::rateReserveForTerm(const EmeaProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SURVEYOR.RESERVEFORTERM", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSurveyorRater::rateExcessForPeril(const EmeaProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SURVEYOR.EXCESSFORPERIL", 1.00);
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

}  // namespace qnm::pricing
