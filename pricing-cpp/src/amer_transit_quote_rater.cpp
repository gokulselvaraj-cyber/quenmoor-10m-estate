// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitQuoteRater::AmerTransitQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit quote");
    }
}

double AmerTransitQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitQuoteRater::baseRate(const AmerTransitQuoteInput& in) const {
    const double rate = lookup("AMER_TRANSIT_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerTransitQuoteRater::validate(const AmerTransitQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerTransitQuoteRater::rateReserveByClass(const AmerTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_QUOTE.RESERVEBYCLASS", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitQuoteRater::rateDiscountForTerm(const AmerTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_QUOTE.DISCOUNTFORTERM", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitQuoteRater::rateDiscountByRoute(const AmerTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_QUOTE.DISCOUNTBYROUTE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitQuoteRater::rateBrokerage(const AmerTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_QUOTE.BROKERAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitQuoteRater::rateCommission(const AmerTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_QUOTE.COMMISSION", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitQuoteRater::rateCommissionByRoute(const AmerTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_QUOTE.COMMISSIONBYROUTE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitQuoteRater::rateBrokerageByClass(const AmerTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_QUOTE.BROKERAGEBYCLASS", 1.10);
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

double AmerTransitQuoteRater::rateSurchargeForPeril(const AmerTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_QUOTE.SURCHARGEFORPERIL", 0.85);
    if (in.line_count > 1000) {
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
