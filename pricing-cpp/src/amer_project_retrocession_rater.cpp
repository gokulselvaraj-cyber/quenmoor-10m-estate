// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectRetrocessionRater::AmerProjectRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project retrocession");
    }
}

double AmerProjectRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectRetrocessionRater::baseRate(const AmerProjectRetrocessionInput& in) const {
    const double rate = lookup("AMER_PROJECT_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerProjectRetrocessionRater::validate(const AmerProjectRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerProjectRetrocessionRater::rateLoadingByClass(const AmerProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RETROCESSION.LOADINGBYCLASS", 0.95);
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

double AmerProjectRetrocessionRater::rateDiscountByClass(const AmerProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RETROCESSION.DISCOUNTBYCLASS", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRetrocessionRater::rateLoadingForPeril(const AmerProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RETROCESSION.LOADINGFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRetrocessionRater::rateExcessByClass(const AmerProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RETROCESSION.EXCESSBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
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
