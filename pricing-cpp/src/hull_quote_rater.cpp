// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullQuoteRater::HullQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull quote");
    }
}

double HullQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullQuoteRater::baseRate(const HullQuoteInput& in) const {
    const double rate = lookup("HULL_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> HullQuoteRater::validate(const HullQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double HullQuoteRater::rateBrokerageForPeril(const HullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_QUOTE.BROKERAGEFORPERIL", 1.10);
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

double HullQuoteRater::rateReserveByRoute(const HullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_QUOTE.RESERVEBYROUTE", 1.00);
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

double HullQuoteRater::rateBrokerageByAge(const HullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_QUOTE.BROKERAGEBYAGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullQuoteRater::rateLoadingByAge(const HullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_QUOTE.LOADINGBYAGE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullQuoteRater::rateLoadingByClass(const HullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_QUOTE.LOADINGBYCLASS", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullQuoteRater::rateSurchargeByRoute(const HullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_QUOTE.SURCHARGEBYROUTE", 1.25);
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

double HullQuoteRater::rateDiscountByRoute(const HullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_QUOTE.DISCOUNTBYROUTE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullQuoteRater::rateExcessByAge(const HullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_QUOTE.EXCESSBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullQuoteRater::rateBrokerage(const HullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_QUOTE.BROKERAGE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullQuoteRater::rateExcessByRoute(const HullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_QUOTE.EXCESSBYROUTE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullQuoteRater::rateDiscountByAge(const HullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_QUOTE.DISCOUNTBYAGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
