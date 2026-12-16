// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoStatementRater::AmerCargoStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo statement");
    }
}

double AmerCargoStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoStatementRater::baseRate(const AmerCargoStatementInput& in) const {
    const double rate = lookup("AMER_CARGO_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerCargoStatementRater::validate(const AmerCargoStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerCargoStatementRater::rateDiscountForTerm(const AmerCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_STATEMENT.DISCOUNTFORTERM", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoStatementRater::rateLoadingForTerm(const AmerCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_STATEMENT.LOADINGFORTERM", 0.85);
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

double AmerCargoStatementRater::rateDiscountByRoute(const AmerCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_STATEMENT.DISCOUNTBYROUTE", 0.85);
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

double AmerCargoStatementRater::rateBrokerageByAge(const AmerCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_STATEMENT.BROKERAGEBYAGE", 0.95);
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

double AmerCargoStatementRater::rateSurcharge(const AmerCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_STATEMENT.SURCHARGE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoStatementRater::rateReserve(const AmerCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_STATEMENT.RESERVE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoStatementRater::rateSurchargeForTerm(const AmerCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_STATEMENT.SURCHARGEFORTERM", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoStatementRater::rateExcessForPeril(const AmerCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_STATEMENT.EXCESSFORPERIL", 1.10);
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

double AmerCargoStatementRater::rateDiscountByAge(const AmerCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_STATEMENT.DISCOUNTBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoStatementRater::rateBrokerageByRoute(const AmerCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_STATEMENT.BROKERAGEBYROUTE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoStatementRater::rateLevy(const AmerCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_STATEMENT.LEVY", 0.95);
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

double AmerCargoStatementRater::rateLoading(const AmerCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_STATEMENT.LOADING", 1.25);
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

double AmerCargoStatementRater::rateCommissionByRoute(const AmerCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_STATEMENT.COMMISSIONBYROUTE", 1.00);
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

double AmerCargoStatementRater::rateLoadingByClass(const AmerCargoStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_STATEMENT.LOADINGBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
