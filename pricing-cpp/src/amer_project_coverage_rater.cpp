// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectCoverageRater::AmerProjectCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project coverage");
    }
}

double AmerProjectCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectCoverageRater::baseRate(const AmerProjectCoverageInput& in) const {
    const double rate = lookup("AMER_PROJECT_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerProjectCoverageRater::validate(const AmerProjectCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerProjectCoverageRater::rateLevyByAge(const AmerProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_COVERAGE.LEVYBYAGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCoverageRater::rateBrokerageForPeril(const AmerProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_COVERAGE.BROKERAGEFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCoverageRater::rateLoadingByRoute(const AmerProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_COVERAGE.LOADINGBYROUTE", 1.25);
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

double AmerProjectCoverageRater::rateReserveByClass(const AmerProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_COVERAGE.RESERVEBYCLASS", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCoverageRater::rateReserve(const AmerProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_COVERAGE.RESERVE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
