// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetSurveyorRater::FleetSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet surveyor");
    }
}

double FleetSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetSurveyorRater::baseRate(const FleetSurveyorInput& in) const {
    const double rate = lookup("FLEET_SURVEYOR.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> FleetSurveyorRater::validate(const FleetSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double FleetSurveyorRater::rateBrokerageForPeril(const FleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SURVEYOR.BROKERAGEFORPERIL", 1.10);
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

double FleetSurveyorRater::rateLoadingByAge(const FleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SURVEYOR.LOADINGBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetSurveyorRater::rateLevyByClass(const FleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SURVEYOR.LEVYBYCLASS", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetSurveyorRater::rateReserve(const FleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SURVEYOR.RESERVE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetSurveyorRater::rateExcessForPeril(const FleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SURVEYOR.EXCESSFORPERIL", 1.00);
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

}  // namespace qnm::pricing
