// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetQuoteRater::ApacFleetQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet quote");
    }
}

double ApacFleetQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetQuoteRater::baseRate(const ApacFleetQuoteInput& in) const {
    const double rate = lookup("APAC_FLEET_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacFleetQuoteRater::validate(const ApacFleetQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacFleetQuoteRater::rateBrokerageForPeril(const ApacFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_QUOTE.BROKERAGEFORPERIL", 0.85);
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

double ApacFleetQuoteRater::rateCommission(const ApacFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_QUOTE.COMMISSION", 1.25);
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

double ApacFleetQuoteRater::rateLevyByClass(const ApacFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_QUOTE.LEVYBYCLASS", 0.95);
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

double ApacFleetQuoteRater::rateExcessByClass(const ApacFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_QUOTE.EXCESSBYCLASS", 1.10);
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

double ApacFleetQuoteRater::rateReserve(const ApacFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_QUOTE.RESERVE", 0.95);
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

double ApacFleetQuoteRater::rateLoadingByClass(const ApacFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_QUOTE.LOADINGBYCLASS", 1.25);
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

}  // namespace qnm::pricing
