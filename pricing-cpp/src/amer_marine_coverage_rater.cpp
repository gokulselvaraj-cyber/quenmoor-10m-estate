// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineCoverageRater::AmerMarineCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine coverage");
    }
}

double AmerMarineCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineCoverageRater::baseRate(const AmerMarineCoverageInput& in) const {
    const double rate = lookup("AMER_MARINE_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerMarineCoverageRater::validate(const AmerMarineCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerMarineCoverageRater::rateLoadingForTerm(const AmerMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COVERAGE.LOADINGFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCoverageRater::rateCommissionForTerm(const AmerMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COVERAGE.COMMISSIONFORTERM", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCoverageRater::rateCommissionForPeril(const AmerMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COVERAGE.COMMISSIONFORPERIL", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCoverageRater::rateDiscountForTerm(const AmerMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COVERAGE.DISCOUNTFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCoverageRater::rateLevyByRoute(const AmerMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COVERAGE.LEVYBYROUTE", 1.10);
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

double AmerMarineCoverageRater::rateBrokerage(const AmerMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COVERAGE.BROKERAGE", 0.95);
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

double AmerMarineCoverageRater::rateReserveForPeril(const AmerMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COVERAGE.RESERVEFORPERIL", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCoverageRater::rateLoadingByAge(const AmerMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COVERAGE.LOADINGBYAGE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCoverageRater::rateExcessForTerm(const AmerMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COVERAGE.EXCESSFORTERM", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCoverageRater::rateLoadingForPeril(const AmerMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COVERAGE.LOADINGFORPERIL", 0.85);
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

double AmerMarineCoverageRater::rateDiscountByAge(const AmerMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COVERAGE.DISCOUNTBYAGE", 0.85);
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

double AmerMarineCoverageRater::rateLevyForPeril(const AmerMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COVERAGE.LEVYFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCoverageRater::rateCommissionByAge(const AmerMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COVERAGE.COMMISSIONBYAGE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCoverageRater::rateDiscountByClass(const AmerMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COVERAGE.DISCOUNTBYCLASS", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
