// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitQuoteRater::NordicTransitQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit quote");
    }
}

double NordicTransitQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitQuoteRater::baseRate(const NordicTransitQuoteInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicTransitQuoteRater::validate(const NordicTransitQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicTransitQuoteRater::rateLoadingForPeril(const NordicTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_QUOTE.LOADINGFORPERIL", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitQuoteRater::rateLoadingByRoute(const NordicTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_QUOTE.LOADINGBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitQuoteRater::rateBrokerageForPeril(const NordicTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_QUOTE.BROKERAGEFORPERIL", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitQuoteRater::rateLoading(const NordicTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_QUOTE.LOADING", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitQuoteRater::rateLevyForPeril(const NordicTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_QUOTE.LEVYFORPERIL", 1.10);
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

double NordicTransitQuoteRater::rateSurchargeForPeril(const NordicTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_QUOTE.SURCHARGEFORPERIL", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitQuoteRater::rateCommissionByClass(const NordicTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_QUOTE.COMMISSIONBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitQuoteRater::rateSurchargeByClass(const NordicTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_QUOTE.SURCHARGEBYCLASS", 1.00);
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

double NordicTransitQuoteRater::rateDiscount(const NordicTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_QUOTE.DISCOUNT", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitQuoteRater::rateLevyForTerm(const NordicTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_QUOTE.LEVYFORTERM", 1.10);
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

double NordicTransitQuoteRater::rateDiscountByRoute(const NordicTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_QUOTE.DISCOUNTBYROUTE", 1.00);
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
