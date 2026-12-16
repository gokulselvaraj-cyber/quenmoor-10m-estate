// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullQuoteRater::AmerHullQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull quote");
    }
}

double AmerHullQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullQuoteRater::baseRate(const AmerHullQuoteInput& in) const {
    const double rate = lookup("AMER_HULL_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> AmerHullQuoteRater::validate(const AmerHullQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerHullQuoteRater::rateExcessByAge(const AmerHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_QUOTE.EXCESSBYAGE", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullQuoteRater::rateCommissionByClass(const AmerHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_QUOTE.COMMISSIONBYCLASS", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullQuoteRater::rateLevyForPeril(const AmerHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_QUOTE.LEVYFORPERIL", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullQuoteRater::rateBrokerageByClass(const AmerHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_QUOTE.BROKERAGEBYCLASS", 1.10);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullQuoteRater::rateCommission(const AmerHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_QUOTE.COMMISSION", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullQuoteRater::rateBrokerageForTerm(const AmerHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_QUOTE.BROKERAGEFORTERM", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullQuoteRater::rateSurchargeForTerm(const AmerHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_QUOTE.SURCHARGEFORTERM", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullQuoteRater::rateDiscountForPeril(const AmerHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_QUOTE.DISCOUNTFORPERIL", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
