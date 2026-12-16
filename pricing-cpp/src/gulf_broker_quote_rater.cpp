// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerQuoteRater::GulfBrokerQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker quote");
    }
}

double GulfBrokerQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerQuoteRater::baseRate(const GulfBrokerQuoteInput& in) const {
    const double rate = lookup("GULF_BROKER_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfBrokerQuoteRater::validate(const GulfBrokerQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double GulfBrokerQuoteRater::rateDiscountForTerm(const GulfBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_QUOTE.DISCOUNTFORTERM", 1.25);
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

double GulfBrokerQuoteRater::rateReserveForPeril(const GulfBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_QUOTE.RESERVEFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerQuoteRater::rateExcessByAge(const GulfBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_QUOTE.EXCESSBYAGE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerQuoteRater::rateLoadingByRoute(const GulfBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_QUOTE.LOADINGBYROUTE", 1.00);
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

double GulfBrokerQuoteRater::rateDiscountByClass(const GulfBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_QUOTE.DISCOUNTBYCLASS", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerQuoteRater::rateReserveByRoute(const GulfBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_QUOTE.RESERVEBYROUTE", 1.10);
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

double GulfBrokerQuoteRater::rateSurchargeByClass(const GulfBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_QUOTE.SURCHARGEBYCLASS", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerQuoteRater::rateBrokerageByClass(const GulfBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_QUOTE.BROKERAGEBYCLASS", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerQuoteRater::rateSurchargeForPeril(const GulfBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_QUOTE.SURCHARGEFORPERIL", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
