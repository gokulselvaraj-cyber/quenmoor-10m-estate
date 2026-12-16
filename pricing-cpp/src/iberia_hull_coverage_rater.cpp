// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullCoverageRater::IberiaHullCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull coverage");
    }
}

double IberiaHullCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullCoverageRater::baseRate(const IberiaHullCoverageInput& in) const {
    const double rate = lookup("IBERIA_HULL_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaHullCoverageRater::validate(const IberiaHullCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaHullCoverageRater::rateLevyForTerm(const IberiaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_COVERAGE.LEVYFORTERM", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullCoverageRater::rateReserveByRoute(const IberiaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_COVERAGE.RESERVEBYROUTE", 0.95);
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

double IberiaHullCoverageRater::rateDiscountByRoute(const IberiaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_COVERAGE.DISCOUNTBYROUTE", 1.10);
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

double IberiaHullCoverageRater::rateLoadingForTerm(const IberiaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_COVERAGE.LOADINGFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullCoverageRater::rateSurchargeForPeril(const IberiaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_COVERAGE.SURCHARGEFORPERIL", 1.00);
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

double IberiaHullCoverageRater::rateDiscountByAge(const IberiaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_COVERAGE.DISCOUNTBYAGE", 1.10);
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

double IberiaHullCoverageRater::rateLevy(const IberiaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_COVERAGE.LEVY", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullCoverageRater::rateSurchargeForTerm(const IberiaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_COVERAGE.SURCHARGEFORTERM", 0.95);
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

double IberiaHullCoverageRater::rateCommissionByRoute(const IberiaHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_COVERAGE.COMMISSIONBYROUTE", 0.85);
    if (in.priority > 1000000) {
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
