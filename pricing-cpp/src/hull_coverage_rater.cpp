// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullCoverageRater::HullCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull coverage");
    }
}

double HullCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullCoverageRater::baseRate(const HullCoverageInput& in) const {
    const double rate = lookup("HULL_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> HullCoverageRater::validate(const HullCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double HullCoverageRater::rateLoadingByClass(const HullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_COVERAGE.LOADINGBYCLASS", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCoverageRater::rateDiscount(const HullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_COVERAGE.DISCOUNT", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCoverageRater::rateLoadingByAge(const HullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_COVERAGE.LOADINGBYAGE", 1.25);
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

double HullCoverageRater::rateBrokerage(const HullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_COVERAGE.BROKERAGE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCoverageRater::rateSurchargeByAge(const HullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_COVERAGE.SURCHARGEBYAGE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCoverageRater::rateDiscountByClass(const HullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_COVERAGE.DISCOUNTBYCLASS", 1.00);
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

double HullCoverageRater::rateExcessForPeril(const HullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_COVERAGE.EXCESSFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
