// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectCurrencyRater::EmeaProjectCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project currency");
    }
}

double EmeaProjectCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectCurrencyRater::baseRate(const EmeaProjectCurrencyInput& in) const {
    const double rate = lookup("EMEA_PROJECT_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaProjectCurrencyRater::validate(const EmeaProjectCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaProjectCurrencyRater::rateCommissionForPeril(const EmeaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CURRENCY.COMMISSIONFORPERIL", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCurrencyRater::rateCommissionByRoute(const EmeaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CURRENCY.COMMISSIONBYROUTE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCurrencyRater::rateExcess(const EmeaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CURRENCY.EXCESS", 0.85);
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

double EmeaProjectCurrencyRater::rateCommissionForTerm(const EmeaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CURRENCY.COMMISSIONFORTERM", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCurrencyRater::rateExcessForPeril(const EmeaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CURRENCY.EXCESSFORPERIL", 0.85);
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

double EmeaProjectCurrencyRater::rateReserveByAge(const EmeaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CURRENCY.RESERVEBYAGE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCurrencyRater::rateReserve(const EmeaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CURRENCY.RESERVE", 0.85);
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

double EmeaProjectCurrencyRater::rateSurchargeForTerm(const EmeaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CURRENCY.SURCHARGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
