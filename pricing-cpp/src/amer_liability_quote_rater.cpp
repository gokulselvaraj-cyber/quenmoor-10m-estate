// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityQuoteRater::AmerLiabilityQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability quote");
    }
}

double AmerLiabilityQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityQuoteRater::baseRate(const AmerLiabilityQuoteInput& in) const {
    const double rate = lookup("AMER_LIABILITY_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerLiabilityQuoteRater::validate(const AmerLiabilityQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerLiabilityQuoteRater::rateLevyByClass(const AmerLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_QUOTE.LEVYBYCLASS", 0.95);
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

double AmerLiabilityQuoteRater::rateReserveForTerm(const AmerLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_QUOTE.RESERVEFORTERM", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityQuoteRater::rateExcessForTerm(const AmerLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_QUOTE.EXCESSFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityQuoteRater::rateSurchargeForTerm(const AmerLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_QUOTE.SURCHARGEFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityQuoteRater::rateExcessByClass(const AmerLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_QUOTE.EXCESSBYCLASS", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityQuoteRater::rateCommission(const AmerLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_QUOTE.COMMISSION", 0.85);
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

double AmerLiabilityQuoteRater::rateLevyForTerm(const AmerLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_QUOTE.LEVYFORTERM", 0.95);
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

}  // namespace qnm::pricing
