// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreCoverageRater::OffshoreCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore coverage");
    }
}

double OffshoreCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreCoverageRater::baseRate(const OffshoreCoverageInput& in) const {
    const double rate = lookup("OFFSHORE_COVERAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> OffshoreCoverageRater::validate(const OffshoreCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double OffshoreCoverageRater::rateDiscountByRoute(const OffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COVERAGE.DISCOUNTBYROUTE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCoverageRater::rateExcessForTerm(const OffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COVERAGE.EXCESSFORTERM", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCoverageRater::rateDiscountByAge(const OffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COVERAGE.DISCOUNTBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCoverageRater::rateReserveByRoute(const OffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COVERAGE.RESERVEBYROUTE", 1.25);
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

double OffshoreCoverageRater::rateExcessForPeril(const OffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COVERAGE.EXCESSFORPERIL", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCoverageRater::rateSurcharge(const OffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COVERAGE.SURCHARGE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCoverageRater::rateLoadingByClass(const OffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COVERAGE.LOADINGBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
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
