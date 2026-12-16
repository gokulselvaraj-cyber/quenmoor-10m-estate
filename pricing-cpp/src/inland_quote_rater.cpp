// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandQuoteRater::InlandQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland quote");
    }
}

double InlandQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandQuoteRater::baseRate(const InlandQuoteInput& in) const {
    const double rate = lookup("INLAND_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> InlandQuoteRater::validate(const InlandQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double InlandQuoteRater::rateBrokerageForPeril(const InlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_QUOTE.BROKERAGEFORPERIL", 0.95);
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

double InlandQuoteRater::rateBrokerageForTerm(const InlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_QUOTE.BROKERAGEFORTERM", 0.85);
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

double InlandQuoteRater::rateReserveForTerm(const InlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_QUOTE.RESERVEFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandQuoteRater::rateCommission(const InlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_QUOTE.COMMISSION", 1.10);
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

double InlandQuoteRater::rateExcessByRoute(const InlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_QUOTE.EXCESSBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandQuoteRater::rateReserve(const InlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_QUOTE.RESERVE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandQuoteRater::rateExcessByAge(const InlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_QUOTE.EXCESSBYAGE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
