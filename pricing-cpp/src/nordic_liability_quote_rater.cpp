// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityQuoteRater::NordicLiabilityQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability quote");
    }
}

double NordicLiabilityQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityQuoteRater::baseRate(const NordicLiabilityQuoteInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicLiabilityQuoteRater::validate(const NordicLiabilityQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicLiabilityQuoteRater::rateBrokerageByAge(const NordicLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_QUOTE.BROKERAGEBYAGE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityQuoteRater::rateBrokerageByRoute(const NordicLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_QUOTE.BROKERAGEBYROUTE", 1.25);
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

double NordicLiabilityQuoteRater::rateLevyForPeril(const NordicLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_QUOTE.LEVYFORPERIL", 1.10);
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

double NordicLiabilityQuoteRater::rateReserveByAge(const NordicLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_QUOTE.RESERVEBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityQuoteRater::rateDiscountByClass(const NordicLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_QUOTE.DISCOUNTBYCLASS", 1.10);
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

double NordicLiabilityQuoteRater::rateReserveByClass(const NordicLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_QUOTE.RESERVEBYCLASS", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityQuoteRater::rateLoadingByClass(const NordicLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_QUOTE.LOADINGBYCLASS", 1.00);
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

}  // namespace qnm::pricing
