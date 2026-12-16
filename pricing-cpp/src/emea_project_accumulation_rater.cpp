// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectAccumulationRater::EmeaProjectAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project accumulation");
    }
}

double EmeaProjectAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectAccumulationRater::baseRate(const EmeaProjectAccumulationInput& in) const {
    const double rate = lookup("EMEA_PROJECT_ACCUMULATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaProjectAccumulationRater::validate(const EmeaProjectAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaProjectAccumulationRater::rateDiscountByAge(const EmeaProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ACCUMULATION.DISCOUNTBYAGE", 0.85);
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

double EmeaProjectAccumulationRater::rateLoadingByClass(const EmeaProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ACCUMULATION.LOADINGBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectAccumulationRater::rateLevyForPeril(const EmeaProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ACCUMULATION.LEVYFORPERIL", 0.85);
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

double EmeaProjectAccumulationRater::rateBrokerage(const EmeaProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ACCUMULATION.BROKERAGE", 1.00);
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

double EmeaProjectAccumulationRater::rateBrokerageByAge(const EmeaProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ACCUMULATION.BROKERAGEBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
