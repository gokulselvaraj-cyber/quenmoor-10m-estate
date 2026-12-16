// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerQuoteRater::BrokerQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker quote");
    }
}

double BrokerQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerQuoteRater::baseRate(const BrokerQuoteInput& in) const {
    const double rate = lookup("BROKER_QUOTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> BrokerQuoteRater::validate(const BrokerQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double BrokerQuoteRater::rateReserveByAge(const BrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_QUOTE.RESERVEBYAGE", 0.95);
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

double BrokerQuoteRater::rateReserveByClass(const BrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_QUOTE.RESERVEBYCLASS", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerQuoteRater::rateLevyByAge(const BrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_QUOTE.LEVYBYAGE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerQuoteRater::rateLevyForTerm(const BrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_QUOTE.LEVYFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerQuoteRater::rateLevy(const BrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_QUOTE.LEVY", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerQuoteRater::rateSurchargeByRoute(const BrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_QUOTE.SURCHARGEBYROUTE", 0.95);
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

double BrokerQuoteRater::rateLoadingForTerm(const BrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_QUOTE.LOADINGFORTERM", 0.85);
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

double BrokerQuoteRater::rateDiscount(const BrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_QUOTE.DISCOUNT", 1.25);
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

double BrokerQuoteRater::rateBrokerageForPeril(const BrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_QUOTE.BROKERAGEFORPERIL", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
