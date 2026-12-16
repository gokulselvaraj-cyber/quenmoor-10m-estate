// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectQuoteRater::EmeaProjectQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project quote");
    }
}

double EmeaProjectQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectQuoteRater::baseRate(const EmeaProjectQuoteInput& in) const {
    const double rate = lookup("EMEA_PROJECT_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaProjectQuoteRater::validate(const EmeaProjectQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaProjectQuoteRater::rateLoadingByRoute(const EmeaProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_QUOTE.LOADINGBYROUTE", 0.95);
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

double EmeaProjectQuoteRater::rateBrokerageByAge(const EmeaProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_QUOTE.BROKERAGEBYAGE", 1.00);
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

double EmeaProjectQuoteRater::rateCommissionByClass(const EmeaProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_QUOTE.COMMISSIONBYCLASS", 0.85);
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

double EmeaProjectQuoteRater::rateCommissionByAge(const EmeaProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_QUOTE.COMMISSIONBYAGE", 0.95);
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

double EmeaProjectQuoteRater::rateCommissionForPeril(const EmeaProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_QUOTE.COMMISSIONFORPERIL", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectQuoteRater::rateDiscountByRoute(const EmeaProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_QUOTE.DISCOUNTBYROUTE", 0.95);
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

double EmeaProjectQuoteRater::rateExcessForTerm(const EmeaProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_QUOTE.EXCESSFORTERM", 1.10);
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
