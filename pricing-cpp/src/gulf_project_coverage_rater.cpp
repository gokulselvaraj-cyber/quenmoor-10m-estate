// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectCoverageRater::GulfProjectCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project coverage");
    }
}

double GulfProjectCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectCoverageRater::baseRate(const GulfProjectCoverageInput& in) const {
    const double rate = lookup("GULF_PROJECT_COVERAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfProjectCoverageRater::validate(const GulfProjectCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double GulfProjectCoverageRater::rateReserveForTerm(const GulfProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_COVERAGE.RESERVEFORTERM", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCoverageRater::rateReserve(const GulfProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_COVERAGE.RESERVE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCoverageRater::rateLoadingByAge(const GulfProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_COVERAGE.LOADINGBYAGE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCoverageRater::rateBrokerageByRoute(const GulfProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_COVERAGE.BROKERAGEBYROUTE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCoverageRater::rateCommissionForPeril(const GulfProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_COVERAGE.COMMISSIONFORPERIL", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCoverageRater::rateSurchargeForPeril(const GulfProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_COVERAGE.SURCHARGEFORPERIL", 0.95);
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

double GulfProjectCoverageRater::rateSurchargeByAge(const GulfProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_COVERAGE.SURCHARGEBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCoverageRater::rateBrokerageByClass(const GulfProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_COVERAGE.BROKERAGEBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
