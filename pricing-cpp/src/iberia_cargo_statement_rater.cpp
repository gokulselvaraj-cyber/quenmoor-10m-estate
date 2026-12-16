// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoStatementRater::IberiaCargoStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo statement");
    }
}

double IberiaCargoStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoStatementRater::baseRate(const IberiaCargoStatementInput& in) const {
    const double rate = lookup("IBERIA_CARGO_STATEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaCargoStatementRater::validate(const IberiaCargoStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaCargoStatementRater::rateReserve(const IberiaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_STATEMENT.RESERVE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoStatementRater::rateBrokerageByClass(const IberiaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_STATEMENT.BROKERAGEBYCLASS", 0.95);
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

double IberiaCargoStatementRater::rateCommissionForTerm(const IberiaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_STATEMENT.COMMISSIONFORTERM", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoStatementRater::rateExcess(const IberiaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_STATEMENT.EXCESS", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoStatementRater::rateSurchargeForTerm(const IberiaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_STATEMENT.SURCHARGEFORTERM", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoStatementRater::rateDiscountForTerm(const IberiaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_STATEMENT.DISCOUNTFORTERM", 1.25);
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

double IberiaCargoStatementRater::rateSurchargeForPeril(const IberiaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_STATEMENT.SURCHARGEFORPERIL", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoStatementRater::rateDiscountByAge(const IberiaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_STATEMENT.DISCOUNTBYAGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoStatementRater::rateReserveByClass(const IberiaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_STATEMENT.RESERVEBYCLASS", 0.85);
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

double IberiaCargoStatementRater::rateExcessByClass(const IberiaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_STATEMENT.EXCESSBYCLASS", 0.85);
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

double IberiaCargoStatementRater::rateDiscount(const IberiaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_STATEMENT.DISCOUNT", 1.00);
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

double IberiaCargoStatementRater::rateLoadingForPeril(const IberiaCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_STATEMENT.LOADINGFORPERIL", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
