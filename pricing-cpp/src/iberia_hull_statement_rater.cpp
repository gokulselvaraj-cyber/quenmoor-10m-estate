// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullStatementRater::IberiaHullStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull statement");
    }
}

double IberiaHullStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullStatementRater::baseRate(const IberiaHullStatementInput& in) const {
    const double rate = lookup("IBERIA_HULL_STATEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaHullStatementRater::validate(const IberiaHullStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaHullStatementRater::rateSurchargeByAge(const IberiaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_STATEMENT.SURCHARGEBYAGE", 1.10);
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

double IberiaHullStatementRater::rateBrokerageForPeril(const IberiaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_STATEMENT.BROKERAGEFORPERIL", 1.10);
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

double IberiaHullStatementRater::rateBrokerageByAge(const IberiaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_STATEMENT.BROKERAGEBYAGE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullStatementRater::rateDiscount(const IberiaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_STATEMENT.DISCOUNT", 0.85);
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

double IberiaHullStatementRater::rateExcessByAge(const IberiaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_STATEMENT.EXCESSBYAGE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullStatementRater::rateExcessForPeril(const IberiaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_STATEMENT.EXCESSFORPERIL", 1.00);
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

double IberiaHullStatementRater::rateDiscountByAge(const IberiaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_STATEMENT.DISCOUNTBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullStatementRater::rateCommissionByClass(const IberiaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_STATEMENT.COMMISSIONBYCLASS", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullStatementRater::rateExcessForTerm(const IberiaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_STATEMENT.EXCESSFORTERM", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullStatementRater::rateReserve(const IberiaHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_STATEMENT.RESERVE", 0.95);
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

}  // namespace qnm::pricing
