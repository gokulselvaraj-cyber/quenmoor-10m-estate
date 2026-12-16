// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectAccumulationRater::AmerProjectAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project accumulation");
    }
}

double AmerProjectAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectAccumulationRater::baseRate(const AmerProjectAccumulationInput& in) const {
    const double rate = lookup("AMER_PROJECT_ACCUMULATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerProjectAccumulationRater::validate(const AmerProjectAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerProjectAccumulationRater::rateDiscountForPeril(const AmerProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ACCUMULATION.DISCOUNTFORPERIL", 0.85);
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

double AmerProjectAccumulationRater::rateExcessForTerm(const AmerProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ACCUMULATION.EXCESSFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectAccumulationRater::rateBrokerage(const AmerProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ACCUMULATION.BROKERAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectAccumulationRater::rateExcessByAge(const AmerProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ACCUMULATION.EXCESSBYAGE", 0.95);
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

double AmerProjectAccumulationRater::rateLoadingByRoute(const AmerProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ACCUMULATION.LOADINGBYROUTE", 0.95);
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

double AmerProjectAccumulationRater::rateBrokerageByClass(const AmerProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ACCUMULATION.BROKERAGEBYCLASS", 1.10);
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

double AmerProjectAccumulationRater::rateDiscountForTerm(const AmerProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ACCUMULATION.DISCOUNTFORTERM", 0.85);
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
