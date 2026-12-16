// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoCoverageRater::AmerCargoCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo coverage");
    }
}

double AmerCargoCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoCoverageRater::baseRate(const AmerCargoCoverageInput& in) const {
    const double rate = lookup("AMER_CARGO_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerCargoCoverageRater::validate(const AmerCargoCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerCargoCoverageRater::rateCommissionByClass(const AmerCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COVERAGE.COMMISSIONBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCoverageRater::rateReserveForPeril(const AmerCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COVERAGE.RESERVEFORPERIL", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCoverageRater::rateReserve(const AmerCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COVERAGE.RESERVE", 0.95);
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

double AmerCargoCoverageRater::rateReserveByAge(const AmerCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COVERAGE.RESERVEBYAGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCoverageRater::rateDiscountForPeril(const AmerCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COVERAGE.DISCOUNTFORPERIL", 0.85);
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

double AmerCargoCoverageRater::rateBrokerageByClass(const AmerCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COVERAGE.BROKERAGEBYCLASS", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCoverageRater::rateCommissionByRoute(const AmerCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COVERAGE.COMMISSIONBYROUTE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCoverageRater::rateCommissionForTerm(const AmerCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COVERAGE.COMMISSIONFORTERM", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCoverageRater::rateLoading(const AmerCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COVERAGE.LOADING", 1.25);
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

}  // namespace qnm::pricing
