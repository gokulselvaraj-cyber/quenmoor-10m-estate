// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageStatementRater::AmerStorageStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage statement");
    }
}

double AmerStorageStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageStatementRater::baseRate(const AmerStorageStatementInput& in) const {
    const double rate = lookup("AMER_STORAGE_STATEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerStorageStatementRater::validate(const AmerStorageStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerStorageStatementRater::rateReserveByRoute(const AmerStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_STATEMENT.RESERVEBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageStatementRater::rateLoadingByRoute(const AmerStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_STATEMENT.LOADINGBYROUTE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageStatementRater::rateCommissionForTerm(const AmerStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_STATEMENT.COMMISSIONFORTERM", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageStatementRater::rateLoadingByAge(const AmerStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_STATEMENT.LOADINGBYAGE", 1.10);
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

double AmerStorageStatementRater::rateExcess(const AmerStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_STATEMENT.EXCESS", 0.95);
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

double AmerStorageStatementRater::rateBrokerageByRoute(const AmerStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_STATEMENT.BROKERAGEBYROUTE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageStatementRater::rateReserveForTerm(const AmerStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_STATEMENT.RESERVEFORTERM", 1.10);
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

double AmerStorageStatementRater::rateLoadingByClass(const AmerStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_STATEMENT.LOADINGBYCLASS", 0.85);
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

double AmerStorageStatementRater::rateReserveForPeril(const AmerStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_STATEMENT.RESERVEFORPERIL", 1.00);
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

double AmerStorageStatementRater::rateCommissionByAge(const AmerStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_STATEMENT.COMMISSIONBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageStatementRater::rateSurchargeForPeril(const AmerStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_STATEMENT.SURCHARGEFORPERIL", 0.85);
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

double AmerStorageStatementRater::rateExcessForPeril(const AmerStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_STATEMENT.EXCESSFORPERIL", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageStatementRater::rateDiscountForPeril(const AmerStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_STATEMENT.DISCOUNTFORPERIL", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageStatementRater::rateSurchargeByAge(const AmerStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_STATEMENT.SURCHARGEBYAGE", 0.85);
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

}  // namespace qnm::pricing
