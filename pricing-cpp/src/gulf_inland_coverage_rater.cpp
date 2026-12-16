// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandCoverageRater::GulfInlandCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland coverage");
    }
}

double GulfInlandCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandCoverageRater::baseRate(const GulfInlandCoverageInput& in) const {
    const double rate = lookup("GULF_INLAND_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfInlandCoverageRater::validate(const GulfInlandCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double GulfInlandCoverageRater::rateBrokerage(const GulfInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_COVERAGE.BROKERAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandCoverageRater::rateLoading(const GulfInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_COVERAGE.LOADING", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandCoverageRater::rateSurcharge(const GulfInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_COVERAGE.SURCHARGE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandCoverageRater::rateSurchargeForPeril(const GulfInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_COVERAGE.SURCHARGEFORPERIL", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandCoverageRater::rateReserveByClass(const GulfInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_COVERAGE.RESERVEBYCLASS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
