// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineQuoteRater::NordicMarineQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine quote");
    }
}

double NordicMarineQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineQuoteRater::baseRate(const NordicMarineQuoteInput& in) const {
    const double rate = lookup("NORDIC_MARINE_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicMarineQuoteRater::validate(const NordicMarineQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicMarineQuoteRater::rateSurchargeForPeril(const NordicMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_QUOTE.SURCHARGEFORPERIL", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineQuoteRater::rateCommissionForPeril(const NordicMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_QUOTE.COMMISSIONFORPERIL", 0.85);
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

double NordicMarineQuoteRater::rateExcessForTerm(const NordicMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_QUOTE.EXCESSFORTERM", 0.95);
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

double NordicMarineQuoteRater::rateLevyForTerm(const NordicMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_QUOTE.LEVYFORTERM", 1.25);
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

double NordicMarineQuoteRater::rateExcessForPeril(const NordicMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_QUOTE.EXCESSFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineQuoteRater::rateDiscountForPeril(const NordicMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_QUOTE.DISCOUNTFORPERIL", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineQuoteRater::rateSurcharge(const NordicMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_QUOTE.SURCHARGE", 0.85);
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

double NordicMarineQuoteRater::rateDiscount(const NordicMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_QUOTE.DISCOUNT", 0.95);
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

double NordicMarineQuoteRater::rateCommissionByClass(const NordicMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_QUOTE.COMMISSIONBYCLASS", 1.25);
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

double NordicMarineQuoteRater::rateExcessByRoute(const NordicMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_QUOTE.EXCESSBYROUTE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
