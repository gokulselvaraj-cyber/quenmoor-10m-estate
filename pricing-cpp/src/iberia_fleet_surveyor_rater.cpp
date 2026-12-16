// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetSurveyorRater::IberiaFleetSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet surveyor");
    }
}

double IberiaFleetSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetSurveyorRater::baseRate(const IberiaFleetSurveyorInput& in) const {
    const double rate = lookup("IBERIA_FLEET_SURVEYOR.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaFleetSurveyorRater::validate(const IberiaFleetSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaFleetSurveyorRater::rateLoadingForTerm(const IberiaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SURVEYOR.LOADINGFORTERM", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSurveyorRater::rateSurchargeByRoute(const IberiaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SURVEYOR.SURCHARGEBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSurveyorRater::rateDiscountByAge(const IberiaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SURVEYOR.DISCOUNTBYAGE", 1.10);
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

double IberiaFleetSurveyorRater::rateLoadingForPeril(const IberiaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SURVEYOR.LOADINGFORPERIL", 1.25);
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

double IberiaFleetSurveyorRater::rateExcessByClass(const IberiaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SURVEYOR.EXCESSBYCLASS", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSurveyorRater::rateLevyByRoute(const IberiaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SURVEYOR.LEVYBYROUTE", 0.85);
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

}  // namespace qnm::pricing
