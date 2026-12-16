// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullSurveyorRater::HullSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull surveyor");
    }
}

double HullSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullSurveyorRater::baseRate(const HullSurveyorInput& in) const {
    const double rate = lookup("HULL_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> HullSurveyorRater::validate(const HullSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double HullSurveyorRater::rateExcessByRoute(const HullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SURVEYOR.EXCESSBYROUTE", 0.95);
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

double HullSurveyorRater::rateLoadingForPeril(const HullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SURVEYOR.LOADINGFORPERIL", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullSurveyorRater::rateBrokerageForTerm(const HullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SURVEYOR.BROKERAGEFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullSurveyorRater::rateCommissionByAge(const HullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SURVEYOR.COMMISSIONBYAGE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullSurveyorRater::rateBrokerageByClass(const HullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SURVEYOR.BROKERAGEBYCLASS", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
