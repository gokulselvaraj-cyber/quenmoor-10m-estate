// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineSurveyorRater::AmerMarineSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine surveyor");
    }
}

double AmerMarineSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineSurveyorRater::baseRate(const AmerMarineSurveyorInput& in) const {
    const double rate = lookup("AMER_MARINE_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerMarineSurveyorRater::validate(const AmerMarineSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerMarineSurveyorRater::rateLevyByClass(const AmerMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SURVEYOR.LEVYBYCLASS", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineSurveyorRater::rateLevy(const AmerMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SURVEYOR.LEVY", 0.95);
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

double AmerMarineSurveyorRater::rateBrokerageForTerm(const AmerMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SURVEYOR.BROKERAGEFORTERM", 1.10);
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

double AmerMarineSurveyorRater::rateCommissionForPeril(const AmerMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SURVEYOR.COMMISSIONFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineSurveyorRater::rateReserveForPeril(const AmerMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SURVEYOR.RESERVEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
