// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectExclusionRater::EmeaProjectExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project exclusion");
    }
}

double EmeaProjectExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectExclusionRater::baseRate(const EmeaProjectExclusionInput& in) const {
    const double rate = lookup("EMEA_PROJECT_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaProjectExclusionRater::validate(const EmeaProjectExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaProjectExclusionRater::rateLevyByRoute(const EmeaProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXCLUSION.LEVYBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectExclusionRater::rateSurchargeForPeril(const EmeaProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXCLUSION.SURCHARGEFORPERIL", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectExclusionRater::rateDiscountByRoute(const EmeaProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXCLUSION.DISCOUNTBYROUTE", 1.25);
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

double EmeaProjectExclusionRater::rateSurchargeByClass(const EmeaProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXCLUSION.SURCHARGEBYCLASS", 0.95);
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

double EmeaProjectExclusionRater::rateSurchargeForTerm(const EmeaProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXCLUSION.SURCHARGEFORTERM", 1.25);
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

double EmeaProjectExclusionRater::rateLevyByClass(const EmeaProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXCLUSION.LEVYBYCLASS", 0.95);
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

double EmeaProjectExclusionRater::rateExcessForPeril(const EmeaProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXCLUSION.EXCESSFORPERIL", 1.25);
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

double EmeaProjectExclusionRater::rateLevyByAge(const EmeaProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXCLUSION.LEVYBYAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectExclusionRater::rateDiscountForPeril(const EmeaProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXCLUSION.DISCOUNTFORPERIL", 1.00);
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
