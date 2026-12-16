// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullSurveyorRater::AmerHullSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull surveyor");
    }
}

double AmerHullSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullSurveyorRater::baseRate(const AmerHullSurveyorInput& in) const {
    const double rate = lookup("AMER_HULL_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerHullSurveyorRater::validate(const AmerHullSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerHullSurveyorRater::rateCommission(const AmerHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SURVEYOR.COMMISSION", 1.00);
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

double AmerHullSurveyorRater::rateBrokerageForTerm(const AmerHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SURVEYOR.BROKERAGEFORTERM", 1.25);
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

double AmerHullSurveyorRater::rateReserve(const AmerHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SURVEYOR.RESERVE", 0.95);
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

double AmerHullSurveyorRater::rateCommissionByRoute(const AmerHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SURVEYOR.COMMISSIONBYROUTE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullSurveyorRater::rateCommissionByClass(const AmerHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SURVEYOR.COMMISSIONBYCLASS", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullSurveyorRater::rateLevyForPeril(const AmerHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SURVEYOR.LEVYFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullSurveyorRater::rateSurchargeForTerm(const AmerHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SURVEYOR.SURCHARGEFORTERM", 1.25);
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

double AmerHullSurveyorRater::rateBrokerageByClass(const AmerHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SURVEYOR.BROKERAGEBYCLASS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullSurveyorRater::rateSurchargeByRoute(const AmerHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SURVEYOR.SURCHARGEBYROUTE", 0.95);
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

double AmerHullSurveyorRater::rateDiscountForTerm(const AmerHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_SURVEYOR.DISCOUNTFORTERM", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
