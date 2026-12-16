// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectEndorsementRater::AmerProjectEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project endorsement");
    }
}

double AmerProjectEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectEndorsementRater::baseRate(const AmerProjectEndorsementInput& in) const {
    const double rate = lookup("AMER_PROJECT_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerProjectEndorsementRater::validate(const AmerProjectEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerProjectEndorsementRater::rateCommissionForTerm(const AmerProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ENDORSEMENT.COMMISSIONFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectEndorsementRater::rateDiscountByAge(const AmerProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ENDORSEMENT.DISCOUNTBYAGE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectEndorsementRater::rateLoadingForPeril(const AmerProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ENDORSEMENT.LOADINGFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectEndorsementRater::rateSurchargeForTerm(const AmerProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ENDORSEMENT.SURCHARGEFORTERM", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectEndorsementRater::rateBrokerageForPeril(const AmerProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ENDORSEMENT.BROKERAGEFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
