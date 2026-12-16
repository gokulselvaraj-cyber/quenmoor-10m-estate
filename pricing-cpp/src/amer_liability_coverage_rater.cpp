// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityCoverageRater::AmerLiabilityCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability coverage");
    }
}

double AmerLiabilityCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityCoverageRater::baseRate(const AmerLiabilityCoverageInput& in) const {
    const double rate = lookup("AMER_LIABILITY_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerLiabilityCoverageRater::validate(const AmerLiabilityCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerLiabilityCoverageRater::rateDiscountByRoute(const AmerLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COVERAGE.DISCOUNTBYROUTE", 1.00);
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

double AmerLiabilityCoverageRater::rateReserveForTerm(const AmerLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COVERAGE.RESERVEFORTERM", 1.00);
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

double AmerLiabilityCoverageRater::rateReserveByAge(const AmerLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COVERAGE.RESERVEBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCoverageRater::rateReserveByRoute(const AmerLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COVERAGE.RESERVEBYROUTE", 0.95);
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

double AmerLiabilityCoverageRater::rateLevyByAge(const AmerLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COVERAGE.LEVYBYAGE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCoverageRater::rateDiscountForPeril(const AmerLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COVERAGE.DISCOUNTFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCoverageRater::rateLoadingForPeril(const AmerLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COVERAGE.LOADINGFORPERIL", 1.10);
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
