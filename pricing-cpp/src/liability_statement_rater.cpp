// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityStatementRater::LiabilityStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability statement");
    }
}

double LiabilityStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityStatementRater::baseRate(const LiabilityStatementInput& in) const {
    const double rate = lookup("LIABILITY_STATEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> LiabilityStatementRater::validate(const LiabilityStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double LiabilityStatementRater::rateLoadingByAge(const LiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_STATEMENT.LOADINGBYAGE", 0.95);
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

double LiabilityStatementRater::rateLevy(const LiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_STATEMENT.LEVY", 0.85);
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

double LiabilityStatementRater::rateCommissionForPeril(const LiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_STATEMENT.COMMISSIONFORPERIL", 1.25);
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

double LiabilityStatementRater::rateSurchargeForTerm(const LiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_STATEMENT.SURCHARGEFORTERM", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityStatementRater::rateReserveByRoute(const LiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_STATEMENT.RESERVEBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityStatementRater::rateDiscountByAge(const LiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_STATEMENT.DISCOUNTBYAGE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityStatementRater::rateSurchargeByAge(const LiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_STATEMENT.SURCHARGEBYAGE", 0.85);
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

double LiabilityStatementRater::rateReserveByClass(const LiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_STATEMENT.RESERVEBYCLASS", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityStatementRater::rateLevyByAge(const LiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_STATEMENT.LEVYBYAGE", 1.10);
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
