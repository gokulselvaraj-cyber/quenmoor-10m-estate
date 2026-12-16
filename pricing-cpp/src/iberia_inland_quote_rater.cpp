// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandQuoteRater::IberiaInlandQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland quote");
    }
}

double IberiaInlandQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandQuoteRater::baseRate(const IberiaInlandQuoteInput& in) const {
    const double rate = lookup("IBERIA_INLAND_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaInlandQuoteRater::validate(const IberiaInlandQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double IberiaInlandQuoteRater::rateSurchargeByAge(const IberiaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_QUOTE.SURCHARGEBYAGE", 1.10);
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

double IberiaInlandQuoteRater::rateLevyForTerm(const IberiaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_QUOTE.LEVYFORTERM", 0.85);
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

double IberiaInlandQuoteRater::rateLoadingForTerm(const IberiaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_QUOTE.LOADINGFORTERM", 0.85);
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

double IberiaInlandQuoteRater::rateSurchargeByRoute(const IberiaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_QUOTE.SURCHARGEBYROUTE", 1.00);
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

double IberiaInlandQuoteRater::rateReserve(const IberiaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_QUOTE.RESERVE", 1.10);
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

double IberiaInlandQuoteRater::rateBrokerageForPeril(const IberiaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_QUOTE.BROKERAGEFORPERIL", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandQuoteRater::rateLevyByAge(const IberiaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_QUOTE.LEVYBYAGE", 1.10);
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
