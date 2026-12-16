// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoQuoteRater::GulfCargoQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo quote");
    }
}

double GulfCargoQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoQuoteRater::baseRate(const GulfCargoQuoteInput& in) const {
    const double rate = lookup("GULF_CARGO_QUOTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfCargoQuoteRater::validate(const GulfCargoQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfCargoQuoteRater::rateLevyForTerm(const GulfCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_QUOTE.LEVYFORTERM", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoQuoteRater::rateCommissionByAge(const GulfCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_QUOTE.COMMISSIONBYAGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoQuoteRater::rateExcessForPeril(const GulfCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_QUOTE.EXCESSFORPERIL", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoQuoteRater::rateExcessByClass(const GulfCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_QUOTE.EXCESSBYCLASS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoQuoteRater::rateBrokerage(const GulfCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_QUOTE.BROKERAGE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoQuoteRater::rateCommission(const GulfCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_QUOTE.COMMISSION", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoQuoteRater::rateDiscountByRoute(const GulfCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_QUOTE.DISCOUNTBYROUTE", 0.85);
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

double GulfCargoQuoteRater::rateExcessForTerm(const GulfCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_QUOTE.EXCESSFORTERM", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoQuoteRater::rateReserveForTerm(const GulfCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_QUOTE.RESERVEFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoQuoteRater::rateLoadingForPeril(const GulfCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_QUOTE.LOADINGFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
