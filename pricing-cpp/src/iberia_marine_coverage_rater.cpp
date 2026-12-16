// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineCoverageRater::IberiaMarineCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine coverage");
    }
}

double IberiaMarineCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineCoverageRater::baseRate(const IberiaMarineCoverageInput& in) const {
    const double rate = lookup("IBERIA_MARINE_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaMarineCoverageRater::validate(const IberiaMarineCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaMarineCoverageRater::rateLevy(const IberiaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COVERAGE.LEVY", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCoverageRater::rateLoadingForTerm(const IberiaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COVERAGE.LOADINGFORTERM", 0.95);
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

double IberiaMarineCoverageRater::rateDiscountForPeril(const IberiaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COVERAGE.DISCOUNTFORPERIL", 0.95);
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

double IberiaMarineCoverageRater::rateCommissionByClass(const IberiaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COVERAGE.COMMISSIONBYCLASS", 1.25);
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

double IberiaMarineCoverageRater::rateLoadingByClass(const IberiaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COVERAGE.LOADINGBYCLASS", 1.00);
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

double IberiaMarineCoverageRater::rateLevyByClass(const IberiaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COVERAGE.LEVYBYCLASS", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCoverageRater::rateDiscountForTerm(const IberiaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COVERAGE.DISCOUNTFORTERM", 0.95);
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

double IberiaMarineCoverageRater::rateDiscountByRoute(const IberiaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COVERAGE.DISCOUNTBYROUTE", 1.10);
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

}  // namespace qnm::pricing
