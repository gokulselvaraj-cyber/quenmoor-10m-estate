// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoQuoteRater::EmeaCargoQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo quote");
    }
}

double EmeaCargoQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoQuoteRater::baseRate(const EmeaCargoQuoteInput& in) const {
    const double rate = lookup("EMEA_CARGO_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaCargoQuoteRater::validate(const EmeaCargoQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaCargoQuoteRater::rateReserveByRoute(const EmeaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_QUOTE.RESERVEBYROUTE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoQuoteRater::rateSurchargeByRoute(const EmeaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_QUOTE.SURCHARGEBYROUTE", 0.85);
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

double EmeaCargoQuoteRater::rateLevyForTerm(const EmeaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_QUOTE.LEVYFORTERM", 1.25);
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

double EmeaCargoQuoteRater::rateLoadingForPeril(const EmeaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_QUOTE.LOADINGFORPERIL", 0.95);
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

double EmeaCargoQuoteRater::rateSurchargeForTerm(const EmeaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_QUOTE.SURCHARGEFORTERM", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoQuoteRater::rateDiscountByRoute(const EmeaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_QUOTE.DISCOUNTBYROUTE", 0.85);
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

double EmeaCargoQuoteRater::rateCommissionForPeril(const EmeaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_QUOTE.COMMISSIONFORPERIL", 0.85);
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

double EmeaCargoQuoteRater::rateReserveForPeril(const EmeaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_QUOTE.RESERVEFORPERIL", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoQuoteRater::rateReserveByAge(const EmeaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_QUOTE.RESERVEBYAGE", 1.10);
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

double EmeaCargoQuoteRater::rateDiscountByClass(const EmeaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_QUOTE.DISCOUNTBYCLASS", 1.10);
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

double EmeaCargoQuoteRater::rateBrokerageForTerm(const EmeaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_QUOTE.BROKERAGEFORTERM", 0.85);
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

double EmeaCargoQuoteRater::rateLevy(const EmeaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_QUOTE.LEVY", 1.00);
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

}  // namespace qnm::pricing
