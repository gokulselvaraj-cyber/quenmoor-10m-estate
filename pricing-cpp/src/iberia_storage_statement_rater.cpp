// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageStatementRater::IberiaStorageStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage statement");
    }
}

double IberiaStorageStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageStatementRater::baseRate(const IberiaStorageStatementInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaStorageStatementRater::validate(const IberiaStorageStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double IberiaStorageStatementRater::rateLevy(const IberiaStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_STATEMENT.LEVY", 0.95);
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

double IberiaStorageStatementRater::rateCommissionForTerm(const IberiaStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_STATEMENT.COMMISSIONFORTERM", 1.10);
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

double IberiaStorageStatementRater::rateBrokerageByRoute(const IberiaStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_STATEMENT.BROKERAGEBYROUTE", 1.25);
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

double IberiaStorageStatementRater::rateDiscountForTerm(const IberiaStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_STATEMENT.DISCOUNTFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageStatementRater::rateSurchargeForTerm(const IberiaStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_STATEMENT.SURCHARGEFORTERM", 0.85);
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

double IberiaStorageStatementRater::rateLoading(const IberiaStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_STATEMENT.LOADING", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
