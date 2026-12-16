// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineCancellationRater::IberiaMarineCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine cancellation");
    }
}

double IberiaMarineCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineCancellationRater::baseRate(const IberiaMarineCancellationInput& in) const {
    const double rate = lookup("IBERIA_MARINE_CANCELLATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaMarineCancellationRater::validate(const IberiaMarineCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaMarineCancellationRater::rateLevyForPeril(const IberiaMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CANCELLATION.LEVYFORPERIL", 0.85);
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

double IberiaMarineCancellationRater::rateDiscountByRoute(const IberiaMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CANCELLATION.DISCOUNTBYROUTE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCancellationRater::rateExcessForTerm(const IberiaMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CANCELLATION.EXCESSFORTERM", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCancellationRater::rateExcess(const IberiaMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CANCELLATION.EXCESS", 0.95);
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

double IberiaMarineCancellationRater::rateLevyByRoute(const IberiaMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CANCELLATION.LEVYBYROUTE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCancellationRater::rateLevy(const IberiaMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CANCELLATION.LEVY", 1.00);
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

}  // namespace qnm::pricing
