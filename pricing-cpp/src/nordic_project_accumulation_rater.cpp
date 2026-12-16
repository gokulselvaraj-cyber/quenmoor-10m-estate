// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectAccumulationRater::NordicProjectAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project accumulation");
    }
}

double NordicProjectAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectAccumulationRater::baseRate(const NordicProjectAccumulationInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicProjectAccumulationRater::validate(const NordicProjectAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double NordicProjectAccumulationRater::rateLevyForTerm(const NordicProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ACCUMULATION.LEVYFORTERM", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAccumulationRater::rateExcessByClass(const NordicProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ACCUMULATION.EXCESSBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAccumulationRater::rateDiscountForPeril(const NordicProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ACCUMULATION.DISCOUNTFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAccumulationRater::rateLoadingByAge(const NordicProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ACCUMULATION.LOADINGBYAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAccumulationRater::rateBrokerageForTerm(const NordicProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ACCUMULATION.BROKERAGEFORTERM", 1.00);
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

double NordicProjectAccumulationRater::rateSurcharge(const NordicProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ACCUMULATION.SURCHARGE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAccumulationRater::rateLevyByRoute(const NordicProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ACCUMULATION.LEVYBYROUTE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAccumulationRater::rateExcessByRoute(const NordicProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ACCUMULATION.EXCESSBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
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
