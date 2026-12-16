// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilitySurveyorRater::IberiaLiabilitySurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability surveyor");
    }
}

double IberiaLiabilitySurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilitySurveyorRater::baseRate(const IberiaLiabilitySurveyorInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_SURVEYOR.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaLiabilitySurveyorRater::validate(const IberiaLiabilitySurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double IberiaLiabilitySurveyorRater::rateDiscount(const IberiaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SURVEYOR.DISCOUNT", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySurveyorRater::rateLoadingForPeril(const IberiaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SURVEYOR.LOADINGFORPERIL", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySurveyorRater::rateLevy(const IberiaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SURVEYOR.LEVY", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySurveyorRater::rateBrokerageForTerm(const IberiaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SURVEYOR.BROKERAGEFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySurveyorRater::rateDiscountForTerm(const IberiaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SURVEYOR.DISCOUNTFORTERM", 1.00);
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

double IberiaLiabilitySurveyorRater::rateSurcharge(const IberiaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SURVEYOR.SURCHARGE", 0.85);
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

double IberiaLiabilitySurveyorRater::rateLevyByRoute(const IberiaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SURVEYOR.LEVYBYROUTE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
