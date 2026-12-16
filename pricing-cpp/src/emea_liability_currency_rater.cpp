// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityCurrencyRater::EmeaLiabilityCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability currency");
    }
}

double EmeaLiabilityCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityCurrencyRater::baseRate(const EmeaLiabilityCurrencyInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaLiabilityCurrencyRater::validate(const EmeaLiabilityCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaLiabilityCurrencyRater::rateLevy(const EmeaLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CURRENCY.LEVY", 1.25);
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

double EmeaLiabilityCurrencyRater::rateCommissionByAge(const EmeaLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CURRENCY.COMMISSIONBYAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCurrencyRater::rateLoadingByRoute(const EmeaLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CURRENCY.LOADINGBYROUTE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCurrencyRater::rateReserveByAge(const EmeaLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CURRENCY.RESERVEBYAGE", 1.10);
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

double EmeaLiabilityCurrencyRater::rateLevyForTerm(const EmeaLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CURRENCY.LEVYFORTERM", 1.10);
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

}  // namespace qnm::pricing
