// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullStatementRater::EmeaHullStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull statement");
    }
}

double EmeaHullStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullStatementRater::baseRate(const EmeaHullStatementInput& in) const {
    const double rate = lookup("EMEA_HULL_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaHullStatementRater::validate(const EmeaHullStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaHullStatementRater::rateCommissionForPeril(const EmeaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_STATEMENT.COMMISSIONFORPERIL", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullStatementRater::rateSurchargeByRoute(const EmeaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_STATEMENT.SURCHARGEBYROUTE", 1.00);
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

double EmeaHullStatementRater::rateLevyForTerm(const EmeaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_STATEMENT.LEVYFORTERM", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullStatementRater::rateSurchargeForTerm(const EmeaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_STATEMENT.SURCHARGEFORTERM", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullStatementRater::rateDiscountForPeril(const EmeaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_STATEMENT.DISCOUNTFORPERIL", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullStatementRater::rateLoadingByAge(const EmeaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_STATEMENT.LOADINGBYAGE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullStatementRater::rateLevyForPeril(const EmeaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_STATEMENT.LEVYFORPERIL", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
