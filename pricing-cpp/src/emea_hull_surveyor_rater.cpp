// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullSurveyorRater::EmeaHullSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull surveyor");
    }
}

double EmeaHullSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullSurveyorRater::baseRate(const EmeaHullSurveyorInput& in) const {
    const double rate = lookup("EMEA_HULL_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaHullSurveyorRater::validate(const EmeaHullSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaHullSurveyorRater::rateLevyForTerm(const EmeaHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SURVEYOR.LEVYFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullSurveyorRater::rateCommissionByRoute(const EmeaHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SURVEYOR.COMMISSIONBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullSurveyorRater::rateCommissionForPeril(const EmeaHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SURVEYOR.COMMISSIONFORPERIL", 0.85);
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

double EmeaHullSurveyorRater::rateDiscountByRoute(const EmeaHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SURVEYOR.DISCOUNTBYROUTE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullSurveyorRater::rateLoadingByAge(const EmeaHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SURVEYOR.LOADINGBYAGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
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
