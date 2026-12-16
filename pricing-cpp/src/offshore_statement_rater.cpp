// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreStatementRater::OffshoreStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore statement");
    }
}

double OffshoreStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreStatementRater::baseRate(const OffshoreStatementInput& in) const {
    const double rate = lookup("OFFSHORE_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> OffshoreStatementRater::validate(const OffshoreStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double OffshoreStatementRater::rateBrokerageForTerm(const OffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_STATEMENT.BROKERAGEFORTERM", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreStatementRater::rateLevyByAge(const OffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_STATEMENT.LEVYBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreStatementRater::rateExcessForPeril(const OffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_STATEMENT.EXCESSFORPERIL", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreStatementRater::rateExcess(const OffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_STATEMENT.EXCESS", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreStatementRater::rateLoading(const OffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_STATEMENT.LOADING", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreStatementRater::rateDiscountByAge(const OffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_STATEMENT.DISCOUNTBYAGE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreStatementRater::rateDiscountByRoute(const OffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_STATEMENT.DISCOUNTBYROUTE", 0.85);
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

}  // namespace qnm::pricing
