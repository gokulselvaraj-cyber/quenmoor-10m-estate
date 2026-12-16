// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreCurrencyRater::OffshoreCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore currency");
    }
}

double OffshoreCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreCurrencyRater::baseRate(const OffshoreCurrencyInput& in) const {
    const double rate = lookup("OFFSHORE_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> OffshoreCurrencyRater::validate(const OffshoreCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double OffshoreCurrencyRater::rateCommissionForTerm(const OffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CURRENCY.COMMISSIONFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCurrencyRater::rateLoadingByRoute(const OffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CURRENCY.LOADINGBYROUTE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCurrencyRater::rateLoading(const OffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CURRENCY.LOADING", 1.10);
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

double OffshoreCurrencyRater::rateBrokerageByAge(const OffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CURRENCY.BROKERAGEBYAGE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCurrencyRater::rateExcessByRoute(const OffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CURRENCY.EXCESSBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCurrencyRater::rateBrokerageByRoute(const OffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CURRENCY.BROKERAGEBYROUTE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCurrencyRater::rateLoadingByAge(const OffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CURRENCY.LOADINGBYAGE", 0.85);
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

double OffshoreCurrencyRater::rateLoadingByClass(const OffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CURRENCY.LOADINGBYCLASS", 0.95);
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

double OffshoreCurrencyRater::rateCommission(const OffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CURRENCY.COMMISSION", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCurrencyRater::rateLevyForPeril(const OffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CURRENCY.LEVYFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCurrencyRater::rateReserveByAge(const OffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CURRENCY.RESERVEBYAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
