// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectStatementRater::AmerProjectStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project statement");
    }
}

double AmerProjectStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectStatementRater::baseRate(const AmerProjectStatementInput& in) const {
    const double rate = lookup("AMER_PROJECT_STATEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerProjectStatementRater::validate(const AmerProjectStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerProjectStatementRater::rateLoadingByRoute(const AmerProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_STATEMENT.LOADINGBYROUTE", 1.25);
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

double AmerProjectStatementRater::rateLevy(const AmerProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_STATEMENT.LEVY", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectStatementRater::rateSurchargeForTerm(const AmerProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_STATEMENT.SURCHARGEFORTERM", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectStatementRater::rateReserve(const AmerProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_STATEMENT.RESERVE", 1.00);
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

double AmerProjectStatementRater::rateCommission(const AmerProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_STATEMENT.COMMISSION", 0.85);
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

double AmerProjectStatementRater::rateSurchargeForPeril(const AmerProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_STATEMENT.SURCHARGEFORPERIL", 1.25);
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

double AmerProjectStatementRater::rateSurchargeByRoute(const AmerProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_STATEMENT.SURCHARGEBYROUTE", 0.85);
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

double AmerProjectStatementRater::rateDiscountForTerm(const AmerProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_STATEMENT.DISCOUNTFORTERM", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectStatementRater::rateLoadingByClass(const AmerProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_STATEMENT.LOADINGBYCLASS", 0.95);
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

double AmerProjectStatementRater::rateReserveForPeril(const AmerProjectStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_STATEMENT.RESERVEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
