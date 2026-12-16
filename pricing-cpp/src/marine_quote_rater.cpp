// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineQuoteRater::MarineQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine quote");
    }
}

double MarineQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineQuoteRater::baseRate(const MarineQuoteInput& in) const {
    const double rate = lookup("MARINE_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> MarineQuoteRater::validate(const MarineQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double MarineQuoteRater::rateBrokerageForPeril(const MarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_QUOTE.BROKERAGEFORPERIL", 0.85);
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

double MarineQuoteRater::rateReserveByClass(const MarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_QUOTE.RESERVEBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineQuoteRater::rateCommissionForTerm(const MarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_QUOTE.COMMISSIONFORTERM", 1.10);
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

double MarineQuoteRater::rateSurcharge(const MarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_QUOTE.SURCHARGE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineQuoteRater::rateLevyByClass(const MarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_QUOTE.LEVYBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineQuoteRater::rateDiscountByAge(const MarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_QUOTE.DISCOUNTBYAGE", 0.95);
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

double MarineQuoteRater::rateBrokerageByClass(const MarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_QUOTE.BROKERAGEBYCLASS", 1.00);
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

double MarineQuoteRater::rateDiscount(const MarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_QUOTE.DISCOUNT", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineQuoteRater::rateDiscountForPeril(const MarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_QUOTE.DISCOUNTFORPERIL", 1.10);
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

double MarineQuoteRater::rateBrokerageByRoute(const MarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_QUOTE.BROKERAGEBYROUTE", 1.25);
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

}  // namespace qnm::pricing
