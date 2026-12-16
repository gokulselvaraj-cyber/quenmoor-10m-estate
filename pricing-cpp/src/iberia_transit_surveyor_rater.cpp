// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitSurveyorRater::IberiaTransitSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit surveyor");
    }
}

double IberiaTransitSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitSurveyorRater::baseRate(const IberiaTransitSurveyorInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaTransitSurveyorRater::validate(const IberiaTransitSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaTransitSurveyorRater::rateReserveForTerm(const IberiaTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SURVEYOR.RESERVEFORTERM", 1.00);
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

double IberiaTransitSurveyorRater::rateSurchargeByRoute(const IberiaTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SURVEYOR.SURCHARGEBYROUTE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitSurveyorRater::rateLoadingByAge(const IberiaTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SURVEYOR.LOADINGBYAGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitSurveyorRater::rateSurchargeByClass(const IberiaTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SURVEYOR.SURCHARGEBYCLASS", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitSurveyorRater::rateBrokerageByRoute(const IberiaTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SURVEYOR.BROKERAGEBYROUTE", 1.25);
    if (in.sum_insured > 25000000) {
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
