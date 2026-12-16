// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandClauseRater::GulfInlandClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland clause");
    }
}

double GulfInlandClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandClauseRater::baseRate(const GulfInlandClauseInput& in) const {
    const double rate = lookup("GULF_INLAND_CLAUSE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfInlandClauseRater::validate(const GulfInlandClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double GulfInlandClauseRater::rateDiscountByRoute(const GulfInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAUSE.DISCOUNTBYROUTE", 1.00);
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

double GulfInlandClauseRater::rateLoadingForPeril(const GulfInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAUSE.LOADINGFORPERIL", 0.85);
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

double GulfInlandClauseRater::rateReserveForTerm(const GulfInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAUSE.RESERVEFORTERM", 0.85);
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

double GulfInlandClauseRater::rateCommissionForPeril(const GulfInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAUSE.COMMISSIONFORPERIL", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandClauseRater::rateBrokerageForPeril(const GulfInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAUSE.BROKERAGEFORPERIL", 0.85);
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

double GulfInlandClauseRater::rateCommission(const GulfInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAUSE.COMMISSION", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandClauseRater::rateLevyByAge(const GulfInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAUSE.LEVYBYAGE", 0.95);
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

double GulfInlandClauseRater::rateLoadingByRoute(const GulfInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAUSE.LOADINGBYROUTE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandClauseRater::rateReserveByClass(const GulfInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAUSE.RESERVEBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandClauseRater::rateSurchargeByAge(const GulfInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAUSE.SURCHARGEBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandClauseRater::rateExcessForPeril(const GulfInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAUSE.EXCESSFORPERIL", 0.85);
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

}  // namespace qnm::pricing
