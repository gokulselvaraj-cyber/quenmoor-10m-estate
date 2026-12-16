// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandStatementRater::IberiaInlandStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland statement");
    }
}

double IberiaInlandStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandStatementRater::baseRate(const IberiaInlandStatementInput& in) const {
    const double rate = lookup("IBERIA_INLAND_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaInlandStatementRater::validate(const IberiaInlandStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaInlandStatementRater::rateLevyForPeril(const IberiaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_STATEMENT.LEVYFORPERIL", 0.95);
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

double IberiaInlandStatementRater::rateBrokerageByClass(const IberiaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_STATEMENT.BROKERAGEBYCLASS", 1.10);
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

double IberiaInlandStatementRater::rateBrokerageForTerm(const IberiaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_STATEMENT.BROKERAGEFORTERM", 0.95);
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

double IberiaInlandStatementRater::rateLoadingForPeril(const IberiaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_STATEMENT.LOADINGFORPERIL", 1.10);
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

double IberiaInlandStatementRater::rateSurchargeByAge(const IberiaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_STATEMENT.SURCHARGEBYAGE", 1.10);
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

double IberiaInlandStatementRater::rateReserveForTerm(const IberiaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_STATEMENT.RESERVEFORTERM", 1.10);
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

double IberiaInlandStatementRater::rateDiscountForPeril(const IberiaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_STATEMENT.DISCOUNTFORPERIL", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandStatementRater::rateDiscountByRoute(const IberiaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_STATEMENT.DISCOUNTBYROUTE", 0.95);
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

double IberiaInlandStatementRater::rateExcessForPeril(const IberiaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_STATEMENT.EXCESSFORPERIL", 0.95);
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

double IberiaInlandStatementRater::rateReserveByAge(const IberiaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_STATEMENT.RESERVEBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandStatementRater::rateSurchargeForPeril(const IberiaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_STATEMENT.SURCHARGEFORPERIL", 0.95);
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

double IberiaInlandStatementRater::rateLoadingByRoute(const IberiaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_STATEMENT.LOADINGBYROUTE", 1.10);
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

}  // namespace qnm::pricing
