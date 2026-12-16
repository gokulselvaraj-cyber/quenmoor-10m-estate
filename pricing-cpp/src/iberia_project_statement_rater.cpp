// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectStatementRater::IberiaProjectStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project statement");
    }
}

double IberiaProjectStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectStatementRater::baseRate(const IberiaProjectStatementInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaProjectStatementRater::validate(const IberiaProjectStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaProjectStatementRater::rateDiscount(const IberiaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_STATEMENT.DISCOUNT", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectStatementRater::rateLevy(const IberiaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_STATEMENT.LEVY", 0.95);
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

double IberiaProjectStatementRater::rateBrokerageByAge(const IberiaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_STATEMENT.BROKERAGEBYAGE", 0.95);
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

double IberiaProjectStatementRater::rateCommission(const IberiaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_STATEMENT.COMMISSION", 1.00);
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

double IberiaProjectStatementRater::rateLevyByAge(const IberiaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_STATEMENT.LEVYBYAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectStatementRater::rateLevyByClass(const IberiaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_STATEMENT.LEVYBYCLASS", 0.95);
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

double IberiaProjectStatementRater::rateDiscountForTerm(const IberiaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_STATEMENT.DISCOUNTFORTERM", 1.10);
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

double IberiaProjectStatementRater::rateDiscountByRoute(const IberiaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_STATEMENT.DISCOUNTBYROUTE", 0.85);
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

double IberiaProjectStatementRater::rateLoading(const IberiaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_STATEMENT.LOADING", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectStatementRater::rateSurchargeByClass(const IberiaProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_STATEMENT.SURCHARGEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
