// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreStatementRater::EmeaOffshoreStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore statement");
    }
}

double EmeaOffshoreStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreStatementRater::baseRate(const EmeaOffshoreStatementInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreStatementRater::validate(const EmeaOffshoreStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaOffshoreStatementRater::rateLoadingByAge(const EmeaOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_STATEMENT.LOADINGBYAGE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreStatementRater::rateCommission(const EmeaOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_STATEMENT.COMMISSION", 1.25);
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

double EmeaOffshoreStatementRater::rateBrokerageByClass(const EmeaOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_STATEMENT.BROKERAGEBYCLASS", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreStatementRater::rateLevyByRoute(const EmeaOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_STATEMENT.LEVYBYROUTE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreStatementRater::rateLoadingForTerm(const EmeaOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_STATEMENT.LOADINGFORTERM", 0.95);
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

double EmeaOffshoreStatementRater::rateCommissionForPeril(const EmeaOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_STATEMENT.COMMISSIONFORPERIL", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreStatementRater::rateBrokerage(const EmeaOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_STATEMENT.BROKERAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreStatementRater::rateLevy(const EmeaOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_STATEMENT.LEVY", 1.00);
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

double EmeaOffshoreStatementRater::rateLevyForTerm(const EmeaOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_STATEMENT.LEVYFORTERM", 0.85);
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

}  // namespace qnm::pricing
