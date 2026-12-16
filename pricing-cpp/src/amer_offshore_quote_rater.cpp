// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreQuoteRater::AmerOffshoreQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore quote");
    }
}

double AmerOffshoreQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreQuoteRater::baseRate(const AmerOffshoreQuoteInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerOffshoreQuoteRater::validate(const AmerOffshoreQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerOffshoreQuoteRater::rateLevy(const AmerOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_QUOTE.LEVY", 0.85);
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

double AmerOffshoreQuoteRater::rateSurchargeByClass(const AmerOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_QUOTE.SURCHARGEBYCLASS", 1.10);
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

double AmerOffshoreQuoteRater::rateLoading(const AmerOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_QUOTE.LOADING", 1.10);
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

double AmerOffshoreQuoteRater::rateDiscount(const AmerOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_QUOTE.DISCOUNT", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreQuoteRater::rateSurchargeByRoute(const AmerOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_QUOTE.SURCHARGEBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreQuoteRater::rateBrokerageByRoute(const AmerOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_QUOTE.BROKERAGEBYROUTE", 0.85);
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

double AmerOffshoreQuoteRater::rateLevyByClass(const AmerOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_QUOTE.LEVYBYCLASS", 1.10);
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

double AmerOffshoreQuoteRater::rateLevyByAge(const AmerOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_QUOTE.LEVYBYAGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreQuoteRater::rateReserveForTerm(const AmerOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_QUOTE.RESERVEFORTERM", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreQuoteRater::rateCommission(const AmerOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_QUOTE.COMMISSION", 1.10);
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

}  // namespace qnm::pricing
