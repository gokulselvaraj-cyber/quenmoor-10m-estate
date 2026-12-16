// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandCoverageRater::IberiaInlandCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland coverage");
    }
}

double IberiaInlandCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandCoverageRater::baseRate(const IberiaInlandCoverageInput& in) const {
    const double rate = lookup("IBERIA_INLAND_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaInlandCoverageRater::validate(const IberiaInlandCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaInlandCoverageRater::rateLevyForPeril(const IberiaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COVERAGE.LEVYFORPERIL", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCoverageRater::rateDiscountByClass(const IberiaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COVERAGE.DISCOUNTBYCLASS", 1.00);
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

double IberiaInlandCoverageRater::rateLevyByClass(const IberiaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COVERAGE.LEVYBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCoverageRater::rateReserveByAge(const IberiaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COVERAGE.RESERVEBYAGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCoverageRater::rateLevyByRoute(const IberiaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COVERAGE.LEVYBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCoverageRater::rateReserveForPeril(const IberiaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COVERAGE.RESERVEFORPERIL", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCoverageRater::rateBrokerageByRoute(const IberiaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COVERAGE.BROKERAGEBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCoverageRater::rateLevyForTerm(const IberiaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COVERAGE.LEVYFORTERM", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCoverageRater::rateReserveForTerm(const IberiaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COVERAGE.RESERVEFORTERM", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCoverageRater::rateSurchargeForTerm(const IberiaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COVERAGE.SURCHARGEFORTERM", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
