// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitQuoteRater::IberiaTransitQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit quote");
    }
}

double IberiaTransitQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitQuoteRater::baseRate(const IberiaTransitQuoteInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaTransitQuoteRater::validate(const IberiaTransitQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaTransitQuoteRater::rateLoadingForTerm(const IberiaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_QUOTE.LOADINGFORTERM", 1.10);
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

double IberiaTransitQuoteRater::rateExcessByRoute(const IberiaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_QUOTE.EXCESSBYROUTE", 0.95);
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

double IberiaTransitQuoteRater::rateDiscount(const IberiaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_QUOTE.DISCOUNT", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitQuoteRater::rateBrokerage(const IberiaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_QUOTE.BROKERAGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitQuoteRater::rateExcessByClass(const IberiaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_QUOTE.EXCESSBYCLASS", 1.25);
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

double IberiaTransitQuoteRater::rateSurchargeByRoute(const IberiaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_QUOTE.SURCHARGEBYROUTE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitQuoteRater::rateCommissionByRoute(const IberiaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_QUOTE.COMMISSIONBYROUTE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitQuoteRater::rateSurchargeForTerm(const IberiaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_QUOTE.SURCHARGEFORTERM", 1.25);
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

double IberiaTransitQuoteRater::rateSurchargeByAge(const IberiaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_QUOTE.SURCHARGEBYAGE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitQuoteRater::rateLevyByRoute(const IberiaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_QUOTE.LEVYBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitQuoteRater::rateLevy(const IberiaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_QUOTE.LEVY", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitQuoteRater::rateDiscountByClass(const IberiaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_QUOTE.DISCOUNTBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitQuoteRater::rateReserveByRoute(const IberiaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_QUOTE.RESERVEBYROUTE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
