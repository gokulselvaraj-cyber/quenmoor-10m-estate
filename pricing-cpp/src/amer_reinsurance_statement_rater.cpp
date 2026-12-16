// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceStatementRater::AmerReinsuranceStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance statement");
    }
}

double AmerReinsuranceStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceStatementRater::baseRate(const AmerReinsuranceStatementInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerReinsuranceStatementRater::validate(const AmerReinsuranceStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double AmerReinsuranceStatementRater::rateLoadingByClass(const AmerReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_STATEMENT.LOADINGBYCLASS", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceStatementRater::rateLevyForTerm(const AmerReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_STATEMENT.LEVYFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceStatementRater::rateLoadingForTerm(const AmerReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_STATEMENT.LOADINGFORTERM", 1.10);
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

double AmerReinsuranceStatementRater::rateCommissionByAge(const AmerReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_STATEMENT.COMMISSIONBYAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceStatementRater::rateExcessForTerm(const AmerReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_STATEMENT.EXCESSFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceStatementRater::rateLevyByAge(const AmerReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_STATEMENT.LEVYBYAGE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceStatementRater::rateDiscountForPeril(const AmerReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_STATEMENT.DISCOUNTFORPERIL", 0.95);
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
