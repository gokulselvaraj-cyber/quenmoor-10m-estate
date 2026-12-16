// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandQuoteRater::EmeaInlandQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland quote");
    }
}

double EmeaInlandQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandQuoteRater::baseRate(const EmeaInlandQuoteInput& in) const {
    const double rate = lookup("EMEA_INLAND_QUOTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaInlandQuoteRater::validate(const EmeaInlandQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaInlandQuoteRater::rateBrokerageForTerm(const EmeaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_QUOTE.BROKERAGEFORTERM", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandQuoteRater::rateBrokerage(const EmeaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_QUOTE.BROKERAGE", 1.00);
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

double EmeaInlandQuoteRater::rateExcessByClass(const EmeaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_QUOTE.EXCESSBYCLASS", 0.95);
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

double EmeaInlandQuoteRater::rateLevyByClass(const EmeaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_QUOTE.LEVYBYCLASS", 0.85);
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

double EmeaInlandQuoteRater::rateExcessForPeril(const EmeaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_QUOTE.EXCESSFORPERIL", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandQuoteRater::rateCommissionForTerm(const EmeaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_QUOTE.COMMISSIONFORTERM", 1.25);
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

double EmeaInlandQuoteRater::rateLevyByRoute(const EmeaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_QUOTE.LEVYBYROUTE", 1.00);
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

double EmeaInlandQuoteRater::rateExcessForTerm(const EmeaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_QUOTE.EXCESSFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandQuoteRater::rateLoadingByAge(const EmeaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_QUOTE.LOADINGBYAGE", 1.25);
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

double EmeaInlandQuoteRater::rateDiscountForPeril(const EmeaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_QUOTE.DISCOUNTFORPERIL", 1.25);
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

double EmeaInlandQuoteRater::rateDiscount(const EmeaInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_QUOTE.DISCOUNT", 1.10);
    if (in.priority > 1000) {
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
