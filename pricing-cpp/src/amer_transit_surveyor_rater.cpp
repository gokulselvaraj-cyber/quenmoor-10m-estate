// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitSurveyorRater::AmerTransitSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit surveyor");
    }
}

double AmerTransitSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitSurveyorRater::baseRate(const AmerTransitSurveyorInput& in) const {
    const double rate = lookup("AMER_TRANSIT_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerTransitSurveyorRater::validate(const AmerTransitSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerTransitSurveyorRater::rateCommissionByClass(const AmerTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SURVEYOR.COMMISSIONBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSurveyorRater::rateReserveByAge(const AmerTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SURVEYOR.RESERVEBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSurveyorRater::rateReserveForTerm(const AmerTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SURVEYOR.RESERVEFORTERM", 1.00);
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

double AmerTransitSurveyorRater::rateReserveByRoute(const AmerTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SURVEYOR.RESERVEBYROUTE", 1.10);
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

double AmerTransitSurveyorRater::rateSurchargeForTerm(const AmerTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SURVEYOR.SURCHARGEFORTERM", 1.00);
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

double AmerTransitSurveyorRater::rateExcessByAge(const AmerTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SURVEYOR.EXCESSBYAGE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSurveyorRater::rateLevyByAge(const AmerTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SURVEYOR.LEVYBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSurveyorRater::rateLoading(const AmerTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SURVEYOR.LOADING", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
