// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityStatementRater::GulfLiabilityStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability statement");
    }
}

double GulfLiabilityStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityStatementRater::baseRate(const GulfLiabilityStatementInput& in) const {
    const double rate = lookup("GULF_LIABILITY_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfLiabilityStatementRater::validate(const GulfLiabilityStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double GulfLiabilityStatementRater::rateSurchargeForTerm(const GulfLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_STATEMENT.SURCHARGEFORTERM", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityStatementRater::rateReserveForPeril(const GulfLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_STATEMENT.RESERVEFORPERIL", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityStatementRater::rateLoadingByAge(const GulfLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_STATEMENT.LOADINGBYAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityStatementRater::rateLevyByClass(const GulfLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_STATEMENT.LEVYBYCLASS", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityStatementRater::rateCommissionForPeril(const GulfLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_STATEMENT.COMMISSIONFORPERIL", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityStatementRater::rateExcessForTerm(const GulfLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_STATEMENT.EXCESSFORTERM", 1.10);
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

double GulfLiabilityStatementRater::rateLevy(const GulfLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_STATEMENT.LEVY", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityStatementRater::rateDiscountForPeril(const GulfLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_STATEMENT.DISCOUNTFORPERIL", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityStatementRater::rateLoadingByClass(const GulfLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_STATEMENT.LOADINGBYCLASS", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityStatementRater::rateReserveByRoute(const GulfLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_STATEMENT.RESERVEBYROUTE", 1.25);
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

double GulfLiabilityStatementRater::rateBrokerageByRoute(const GulfLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_STATEMENT.BROKERAGEBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityStatementRater::rateSurcharge(const GulfLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_STATEMENT.SURCHARGE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
