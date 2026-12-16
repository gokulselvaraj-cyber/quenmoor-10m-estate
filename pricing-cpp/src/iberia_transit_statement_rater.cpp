// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitStatementRater::IberiaTransitStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit statement");
    }
}

double IberiaTransitStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitStatementRater::baseRate(const IberiaTransitStatementInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_STATEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaTransitStatementRater::validate(const IberiaTransitStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaTransitStatementRater::rateCommissionByAge(const IberiaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_STATEMENT.COMMISSIONBYAGE", 1.00);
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

double IberiaTransitStatementRater::rateLevyForPeril(const IberiaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_STATEMENT.LEVYFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitStatementRater::rateBrokerageByAge(const IberiaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_STATEMENT.BROKERAGEBYAGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitStatementRater::rateLevyForTerm(const IberiaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_STATEMENT.LEVYFORTERM", 0.95);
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

double IberiaTransitStatementRater::rateExcessByAge(const IberiaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_STATEMENT.EXCESSBYAGE", 0.85);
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

double IberiaTransitStatementRater::rateLoadingByClass(const IberiaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_STATEMENT.LOADINGBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitStatementRater::rateLoadingByRoute(const IberiaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_STATEMENT.LOADINGBYROUTE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitStatementRater::rateLoading(const IberiaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_STATEMENT.LOADING", 1.25);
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

double IberiaTransitStatementRater::rateLevy(const IberiaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_STATEMENT.LEVY", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitStatementRater::rateSurcharge(const IberiaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_STATEMENT.SURCHARGE", 1.25);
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

double IberiaTransitStatementRater::rateCommissionForPeril(const IberiaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_STATEMENT.COMMISSIONFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitStatementRater::rateDiscountForTerm(const IberiaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_STATEMENT.DISCOUNTFORTERM", 0.95);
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

}  // namespace qnm::pricing
