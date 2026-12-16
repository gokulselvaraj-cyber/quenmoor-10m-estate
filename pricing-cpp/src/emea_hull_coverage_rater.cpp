// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullCoverageRater::EmeaHullCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull coverage");
    }
}

double EmeaHullCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullCoverageRater::baseRate(const EmeaHullCoverageInput& in) const {
    const double rate = lookup("EMEA_HULL_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaHullCoverageRater::validate(const EmeaHullCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaHullCoverageRater::rateExcessByClass(const EmeaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COVERAGE.EXCESSBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCoverageRater::rateReserveByClass(const EmeaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COVERAGE.RESERVEBYCLASS", 0.95);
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

double EmeaHullCoverageRater::rateDiscountByRoute(const EmeaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COVERAGE.DISCOUNTBYROUTE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCoverageRater::rateSurchargeByClass(const EmeaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COVERAGE.SURCHARGEBYCLASS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCoverageRater::rateDiscountForPeril(const EmeaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COVERAGE.DISCOUNTFORPERIL", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCoverageRater::rateLevyByRoute(const EmeaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COVERAGE.LEVYBYROUTE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCoverageRater::rateLoadingByRoute(const EmeaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COVERAGE.LOADINGBYROUTE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCoverageRater::rateLevyForTerm(const EmeaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COVERAGE.LEVYFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCoverageRater::rateDiscountForTerm(const EmeaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COVERAGE.DISCOUNTFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCoverageRater::rateLoadingByClass(const EmeaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COVERAGE.LOADINGBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCoverageRater::rateExcessForPeril(const EmeaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COVERAGE.EXCESSFORPERIL", 1.25);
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

double EmeaHullCoverageRater::rateReserve(const EmeaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COVERAGE.RESERVE", 1.25);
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

double EmeaHullCoverageRater::rateReserveByAge(const EmeaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COVERAGE.RESERVEBYAGE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCoverageRater::rateCommissionForTerm(const EmeaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_COVERAGE.COMMISSIONFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
