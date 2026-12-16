// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectAllocationRater::ProjectAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project allocation");
    }
}

double ProjectAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectAllocationRater::baseRate(const ProjectAllocationInput& in) const {
    const double rate = lookup("PROJECT_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ProjectAllocationRater::validate(const ProjectAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ProjectAllocationRater::rateBrokerageForTerm(const ProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ALLOCATION.BROKERAGEFORTERM", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAllocationRater::rateSurchargeForTerm(const ProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ALLOCATION.SURCHARGEFORTERM", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectAllocationRater::rateLoading(const ProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ALLOCATION.LOADING", 0.95);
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

double ProjectAllocationRater::rateSurchargeByClass(const ProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ALLOCATION.SURCHARGEBYCLASS", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
