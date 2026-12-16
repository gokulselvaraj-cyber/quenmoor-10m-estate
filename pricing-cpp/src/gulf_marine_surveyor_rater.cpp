// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineSurveyorRater::GulfMarineSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine surveyor");
    }
}

double GulfMarineSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineSurveyorRater::baseRate(const GulfMarineSurveyorInput& in) const {
    const double rate = lookup("GULF_MARINE_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfMarineSurveyorRater::validate(const GulfMarineSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double GulfMarineSurveyorRater::rateExcessByRoute(const GulfMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_SURVEYOR.EXCESSBYROUTE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineSurveyorRater::rateLoadingForPeril(const GulfMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_SURVEYOR.LOADINGFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineSurveyorRater::rateDiscountByClass(const GulfMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_SURVEYOR.DISCOUNTBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineSurveyorRater::rateLoadingByClass(const GulfMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_SURVEYOR.LOADINGBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineSurveyorRater::rateBrokerageByAge(const GulfMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_SURVEYOR.BROKERAGEBYAGE", 1.10);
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

double GulfMarineSurveyorRater::rateReserveByRoute(const GulfMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_SURVEYOR.RESERVEBYROUTE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineSurveyorRater::rateLevyForPeril(const GulfMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_SURVEYOR.LEVYFORPERIL", 1.10);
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

double GulfMarineSurveyorRater::rateBrokerageByRoute(const GulfMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_SURVEYOR.BROKERAGEBYROUTE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineSurveyorRater::rateCommission(const GulfMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_SURVEYOR.COMMISSION", 1.10);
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

double GulfMarineSurveyorRater::rateExcessByAge(const GulfMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_SURVEYOR.EXCESSBYAGE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineSurveyorRater::rateExcessForTerm(const GulfMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_SURVEYOR.EXCESSFORTERM", 1.00);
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

}  // namespace qnm::pricing
