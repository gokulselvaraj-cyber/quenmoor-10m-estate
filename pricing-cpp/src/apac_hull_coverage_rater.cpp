// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullCoverageRater::ApacHullCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull coverage");
    }
}

double ApacHullCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullCoverageRater::baseRate(const ApacHullCoverageInput& in) const {
    const double rate = lookup("APAC_HULL_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacHullCoverageRater::validate(const ApacHullCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacHullCoverageRater::rateDiscount(const ApacHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COVERAGE.DISCOUNT", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCoverageRater::rateLevyForPeril(const ApacHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COVERAGE.LEVYFORPERIL", 1.00);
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

double ApacHullCoverageRater::rateDiscountForPeril(const ApacHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COVERAGE.DISCOUNTFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCoverageRater::rateExcessByRoute(const ApacHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COVERAGE.EXCESSBYROUTE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCoverageRater::rateDiscountByClass(const ApacHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COVERAGE.DISCOUNTBYCLASS", 1.10);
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

double ApacHullCoverageRater::rateExcessForTerm(const ApacHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COVERAGE.EXCESSFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
