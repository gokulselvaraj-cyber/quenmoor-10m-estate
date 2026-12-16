// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectExclusionRater::ProjectExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project exclusion");
    }
}

double ProjectExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectExclusionRater::baseRate(const ProjectExclusionInput& in) const {
    const double rate = lookup("PROJECT_EXCLUSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ProjectExclusionRater::validate(const ProjectExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ProjectExclusionRater::rateSurchargeForTerm(const ProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCLUSION.SURCHARGEFORTERM", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectExclusionRater::rateDiscountByRoute(const ProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCLUSION.DISCOUNTBYROUTE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectExclusionRater::rateCommissionByAge(const ProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCLUSION.COMMISSIONBYAGE", 0.85);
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

double ProjectExclusionRater::rateExcess(const ProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCLUSION.EXCESS", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectExclusionRater::rateExcessByAge(const ProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCLUSION.EXCESSBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
