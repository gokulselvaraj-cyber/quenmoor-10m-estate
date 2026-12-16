// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoClauseRater::AmerCargoClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo clause");
    }
}

double AmerCargoClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoClauseRater::baseRate(const AmerCargoClauseInput& in) const {
    const double rate = lookup("AMER_CARGO_CLAUSE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerCargoClauseRater::validate(const AmerCargoClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerCargoClauseRater::rateReserveForTerm(const AmerCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CLAUSE.RESERVEFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoClauseRater::rateLevyByRoute(const AmerCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CLAUSE.LEVYBYROUTE", 0.85);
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

double AmerCargoClauseRater::rateExcessForTerm(const AmerCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CLAUSE.EXCESSFORTERM", 0.95);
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

double AmerCargoClauseRater::rateReserveByRoute(const AmerCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CLAUSE.RESERVEBYROUTE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoClauseRater::rateLevy(const AmerCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CLAUSE.LEVY", 1.10);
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

double AmerCargoClauseRater::rateCommissionByAge(const AmerCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CLAUSE.COMMISSIONBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoClauseRater::rateExcess(const AmerCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CLAUSE.EXCESS", 1.10);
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

double AmerCargoClauseRater::rateReserveByAge(const AmerCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CLAUSE.RESERVEBYAGE", 1.10);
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

double AmerCargoClauseRater::rateDiscountByRoute(const AmerCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CLAUSE.DISCOUNTBYROUTE", 1.00);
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

double AmerCargoClauseRater::rateDiscountForPeril(const AmerCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CLAUSE.DISCOUNTFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoClauseRater::rateBrokerageByClass(const AmerCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CLAUSE.BROKERAGEBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoClauseRater::rateLevyByClass(const AmerCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CLAUSE.LEVYBYCLASS", 0.85);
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

double AmerCargoClauseRater::rateCommissionByRoute(const AmerCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CLAUSE.COMMISSIONBYROUTE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoClauseRater::rateReserveForPeril(const AmerCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CLAUSE.RESERVEFORPERIL", 0.95);
    if (in.gross_amount > 50000) {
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
