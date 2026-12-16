// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectCancellationRater::GulfProjectCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project cancellation");
    }
}

double GulfProjectCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectCancellationRater::baseRate(const GulfProjectCancellationInput& in) const {
    const double rate = lookup("GULF_PROJECT_CANCELLATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfProjectCancellationRater::validate(const GulfProjectCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double GulfProjectCancellationRater::rateExcessByClass(const GulfProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CANCELLATION.EXCESSBYCLASS", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCancellationRater::rateExcessForTerm(const GulfProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CANCELLATION.EXCESSFORTERM", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCancellationRater::rateCommissionByClass(const GulfProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CANCELLATION.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCancellationRater::rateDiscountByAge(const GulfProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CANCELLATION.DISCOUNTBYAGE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCancellationRater::rateReserveForTerm(const GulfProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CANCELLATION.RESERVEFORTERM", 1.10);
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

}  // namespace qnm::pricing
