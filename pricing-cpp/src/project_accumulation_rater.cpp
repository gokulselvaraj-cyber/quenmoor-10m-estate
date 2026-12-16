// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectAccumulationRater::ProjectAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project accumulation");
    }
}

double ProjectAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectAccumulationRater::baseRate(const ProjectAccumulationInput& in) const {
    const double rate = lookup("PROJECT_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ProjectAccumulationRater::validate(const ProjectAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ProjectAccumulationRater::rateReserveForPeril(const ProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ACCUMULATION.RESERVEFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAccumulationRater::rateLoadingForPeril(const ProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ACCUMULATION.LOADINGFORPERIL", 0.95);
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

double ProjectAccumulationRater::rateReserveByRoute(const ProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ACCUMULATION.RESERVEBYROUTE", 0.85);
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

double ProjectAccumulationRater::rateReserveForTerm(const ProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ACCUMULATION.RESERVEFORTERM", 1.00);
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
