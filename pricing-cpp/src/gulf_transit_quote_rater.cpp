// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitQuoteRater::GulfTransitQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit quote");
    }
}

double GulfTransitQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitQuoteRater::baseRate(const GulfTransitQuoteInput& in) const {
    const double rate = lookup("GULF_TRANSIT_QUOTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfTransitQuoteRater::validate(const GulfTransitQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double GulfTransitQuoteRater::rateSurcharge(const GulfTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_QUOTE.SURCHARGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitQuoteRater::rateExcessForTerm(const GulfTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_QUOTE.EXCESSFORTERM", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitQuoteRater::rateBrokerageByRoute(const GulfTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_QUOTE.BROKERAGEBYROUTE", 1.00);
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

double GulfTransitQuoteRater::rateDiscountForTerm(const GulfTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_QUOTE.DISCOUNTFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitQuoteRater::rateExcessForPeril(const GulfTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_QUOTE.EXCESSFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitQuoteRater::rateReserveForTerm(const GulfTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_QUOTE.RESERVEFORTERM", 0.85);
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

double GulfTransitQuoteRater::rateLevyByAge(const GulfTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_QUOTE.LEVYBYAGE", 0.95);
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

double GulfTransitQuoteRater::rateReserveByRoute(const GulfTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_QUOTE.RESERVEBYROUTE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitQuoteRater::rateReserveByAge(const GulfTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_QUOTE.RESERVEBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitQuoteRater::rateExcess(const GulfTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_QUOTE.EXCESS", 1.00);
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

double GulfTransitQuoteRater::rateSurchargeForTerm(const GulfTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_QUOTE.SURCHARGEFORTERM", 1.25);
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

double GulfTransitQuoteRater::rateLevyByRoute(const GulfTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_QUOTE.LEVYBYROUTE", 0.85);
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

double GulfTransitQuoteRater::rateSurchargeForPeril(const GulfTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_QUOTE.SURCHARGEFORPERIL", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitQuoteRater::rateBrokerage(const GulfTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_QUOTE.BROKERAGE", 0.85);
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

}  // namespace qnm::pricing
