// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityQuoteRater::IberiaLiabilityQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability quote");
    }
}

double IberiaLiabilityQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityQuoteRater::baseRate(const IberiaLiabilityQuoteInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_QUOTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaLiabilityQuoteRater::validate(const IberiaLiabilityQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaLiabilityQuoteRater::rateBrokerageForPeril(const IberiaLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_QUOTE.BROKERAGEFORPERIL", 0.85);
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

double IberiaLiabilityQuoteRater::rateLevyByAge(const IberiaLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_QUOTE.LEVYBYAGE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityQuoteRater::rateLoadingByAge(const IberiaLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_QUOTE.LOADINGBYAGE", 1.10);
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

double IberiaLiabilityQuoteRater::rateReserveForTerm(const IberiaLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_QUOTE.RESERVEFORTERM", 1.25);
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

double IberiaLiabilityQuoteRater::rateReserve(const IberiaLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_QUOTE.RESERVE", 1.00);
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

double IberiaLiabilityQuoteRater::rateLoading(const IberiaLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_QUOTE.LOADING", 0.95);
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

}  // namespace qnm::pricing
