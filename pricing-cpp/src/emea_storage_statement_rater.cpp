// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageStatementRater::EmeaStorageStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage statement");
    }
}

double EmeaStorageStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageStatementRater::baseRate(const EmeaStorageStatementInput& in) const {
    const double rate = lookup("EMEA_STORAGE_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaStorageStatementRater::validate(const EmeaStorageStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaStorageStatementRater::rateSurchargeForTerm(const EmeaStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_STATEMENT.SURCHARGEFORTERM", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageStatementRater::rateBrokerageForTerm(const EmeaStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_STATEMENT.BROKERAGEFORTERM", 1.00);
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

double EmeaStorageStatementRater::rateLoadingForPeril(const EmeaStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_STATEMENT.LOADINGFORPERIL", 1.00);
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

double EmeaStorageStatementRater::rateLoading(const EmeaStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_STATEMENT.LOADING", 1.10);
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

double EmeaStorageStatementRater::rateExcessForTerm(const EmeaStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_STATEMENT.EXCESSFORTERM", 0.95);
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

double EmeaStorageStatementRater::rateLoadingForTerm(const EmeaStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_STATEMENT.LOADINGFORTERM", 1.25);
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

double EmeaStorageStatementRater::rateDiscountForPeril(const EmeaStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_STATEMENT.DISCOUNTFORPERIL", 0.85);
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

double EmeaStorageStatementRater::rateReserveByRoute(const EmeaStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_STATEMENT.RESERVEBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageStatementRater::rateLoadingByClass(const EmeaStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_STATEMENT.LOADINGBYCLASS", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
