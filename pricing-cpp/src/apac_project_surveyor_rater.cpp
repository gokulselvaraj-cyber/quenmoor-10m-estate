// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectSurveyorRater::ApacProjectSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project surveyor");
    }
}

double ApacProjectSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectSurveyorRater::baseRate(const ApacProjectSurveyorInput& in) const {
    const double rate = lookup("APAC_PROJECT_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacProjectSurveyorRater::validate(const ApacProjectSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacProjectSurveyorRater::rateSurchargeForPeril(const ApacProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SURVEYOR.SURCHARGEFORPERIL", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectSurveyorRater::rateCommissionByRoute(const ApacProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SURVEYOR.COMMISSIONBYROUTE", 1.00);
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

double ApacProjectSurveyorRater::rateSurcharge(const ApacProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SURVEYOR.SURCHARGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectSurveyorRater::rateExcessByClass(const ApacProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SURVEYOR.EXCESSBYCLASS", 1.00);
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

double ApacProjectSurveyorRater::rateExcessForTerm(const ApacProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SURVEYOR.EXCESSFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectSurveyorRater::rateLoadingByAge(const ApacProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SURVEYOR.LOADINGBYAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectSurveyorRater::rateLoadingByClass(const ApacProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SURVEYOR.LOADINGBYCLASS", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
