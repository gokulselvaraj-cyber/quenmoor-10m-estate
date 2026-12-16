// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullStatementRater::GulfHullStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull statement");
    }
}

double GulfHullStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullStatementRater::baseRate(const GulfHullStatementInput& in) const {
    const double rate = lookup("GULF_HULL_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfHullStatementRater::validate(const GulfHullStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double GulfHullStatementRater::rateSurcharge(const GulfHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_STATEMENT.SURCHARGE", 1.25);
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

double GulfHullStatementRater::rateBrokerageByClass(const GulfHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_STATEMENT.BROKERAGEBYCLASS", 0.95);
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

double GulfHullStatementRater::rateDiscountForTerm(const GulfHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_STATEMENT.DISCOUNTFORTERM", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullStatementRater::rateDiscountByClass(const GulfHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_STATEMENT.DISCOUNTBYCLASS", 1.10);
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

double GulfHullStatementRater::rateExcessForTerm(const GulfHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_STATEMENT.EXCESSFORTERM", 1.10);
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

double GulfHullStatementRater::rateLoading(const GulfHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_STATEMENT.LOADING", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullStatementRater::rateLevyByClass(const GulfHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_STATEMENT.LEVYBYCLASS", 1.00);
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

double GulfHullStatementRater::rateCommissionByRoute(const GulfHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_STATEMENT.COMMISSIONBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullStatementRater::rateLevyByRoute(const GulfHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_STATEMENT.LEVYBYROUTE", 0.85);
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

double GulfHullStatementRater::rateLoadingForPeril(const GulfHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_STATEMENT.LOADINGFORPERIL", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullStatementRater::rateSurchargeByAge(const GulfHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_STATEMENT.SURCHARGEBYAGE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullStatementRater::rateExcessByAge(const GulfHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_STATEMENT.EXCESSBYAGE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullStatementRater::rateDiscountForPeril(const GulfHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_STATEMENT.DISCOUNTFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullStatementRater::rateDiscountByRoute(const GulfHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_STATEMENT.DISCOUNTBYROUTE", 0.95);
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
