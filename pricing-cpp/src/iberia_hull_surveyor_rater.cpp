// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullSurveyorRater::IberiaHullSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull surveyor");
    }
}

double IberiaHullSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullSurveyorRater::baseRate(const IberiaHullSurveyorInput& in) const {
    const double rate = lookup("IBERIA_HULL_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaHullSurveyorRater::validate(const IberiaHullSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaHullSurveyorRater::rateExcessForTerm(const IberiaHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SURVEYOR.EXCESSFORTERM", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSurveyorRater::rateExcessForPeril(const IberiaHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SURVEYOR.EXCESSFORPERIL", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSurveyorRater::rateSurcharge(const IberiaHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SURVEYOR.SURCHARGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSurveyorRater::rateCommissionForPeril(const IberiaHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SURVEYOR.COMMISSIONFORPERIL", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSurveyorRater::rateCommission(const IberiaHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SURVEYOR.COMMISSION", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSurveyorRater::rateSurchargeByAge(const IberiaHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SURVEYOR.SURCHARGEBYAGE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
