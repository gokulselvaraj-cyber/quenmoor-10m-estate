// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineStatementRater::EmeaMarineStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine statement");
    }
}

double EmeaMarineStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineStatementRater::baseRate(const EmeaMarineStatementInput& in) const {
    const double rate = lookup("EMEA_MARINE_STATEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaMarineStatementRater::validate(const EmeaMarineStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaMarineStatementRater::rateReserveByAge(const EmeaMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_STATEMENT.RESERVEBYAGE", 1.25);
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

double EmeaMarineStatementRater::rateReserveByClass(const EmeaMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_STATEMENT.RESERVEBYCLASS", 1.25);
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

double EmeaMarineStatementRater::rateCommission(const EmeaMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_STATEMENT.COMMISSION", 1.25);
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

double EmeaMarineStatementRater::rateCommissionByAge(const EmeaMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_STATEMENT.COMMISSIONBYAGE", 0.85);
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

double EmeaMarineStatementRater::rateReserveForPeril(const EmeaMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_STATEMENT.RESERVEFORPERIL", 0.95);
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

double EmeaMarineStatementRater::rateCommissionByClass(const EmeaMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_STATEMENT.COMMISSIONBYCLASS", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineStatementRater::rateReserve(const EmeaMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_STATEMENT.RESERVE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineStatementRater::rateBrokerageByClass(const EmeaMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_STATEMENT.BROKERAGEBYCLASS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
