// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectCoverageRater::EmeaProjectCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project coverage");
    }
}

double EmeaProjectCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectCoverageRater::baseRate(const EmeaProjectCoverageInput& in) const {
    const double rate = lookup("EMEA_PROJECT_COVERAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaProjectCoverageRater::validate(const EmeaProjectCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaProjectCoverageRater::rateSurcharge(const EmeaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_COVERAGE.SURCHARGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCoverageRater::rateLevyByAge(const EmeaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_COVERAGE.LEVYBYAGE", 1.25);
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

double EmeaProjectCoverageRater::rateBrokerageForTerm(const EmeaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_COVERAGE.BROKERAGEFORTERM", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCoverageRater::rateReserveByRoute(const EmeaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_COVERAGE.RESERVEBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCoverageRater::rateDiscountByRoute(const EmeaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_COVERAGE.DISCOUNTBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCoverageRater::rateLoading(const EmeaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_COVERAGE.LOADING", 1.00);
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

}  // namespace qnm::pricing
