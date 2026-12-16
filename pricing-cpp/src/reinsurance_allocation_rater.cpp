// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceAllocationRater::ReinsuranceAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance allocation");
    }
}

double ReinsuranceAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceAllocationRater::baseRate(const ReinsuranceAllocationInput& in) const {
    const double rate = lookup("REINSURANCE_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ReinsuranceAllocationRater::validate(const ReinsuranceAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ReinsuranceAllocationRater::rateLoadingByRoute(const ReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ALLOCATION.LOADINGBYROUTE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceAllocationRater::rateLoadingByClass(const ReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ALLOCATION.LOADINGBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceAllocationRater::rateSurcharge(const ReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ALLOCATION.SURCHARGE", 0.85);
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

double ReinsuranceAllocationRater::rateLevyForTerm(const ReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ALLOCATION.LEVYFORTERM", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceAllocationRater::rateExcessForTerm(const ReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ALLOCATION.EXCESSFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceAllocationRater::rateDiscountForTerm(const ReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ALLOCATION.DISCOUNTFORTERM", 0.95);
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

double ReinsuranceAllocationRater::rateExcessByAge(const ReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ALLOCATION.EXCESSBYAGE", 1.25);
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

}  // namespace qnm::pricing
