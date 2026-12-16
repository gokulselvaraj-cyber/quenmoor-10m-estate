// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullQuoteRater::EmeaHullQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull quote");
    }
}

double EmeaHullQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullQuoteRater::baseRate(const EmeaHullQuoteInput& in) const {
    const double rate = lookup("EMEA_HULL_QUOTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaHullQuoteRater::validate(const EmeaHullQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaHullQuoteRater::rateSurchargeByRoute(const EmeaHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_QUOTE.SURCHARGEBYROUTE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullQuoteRater::rateSurchargeByAge(const EmeaHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_QUOTE.SURCHARGEBYAGE", 1.25);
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

double EmeaHullQuoteRater::rateCommissionByClass(const EmeaHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_QUOTE.COMMISSIONBYCLASS", 0.85);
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

double EmeaHullQuoteRater::rateExcessByAge(const EmeaHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_QUOTE.EXCESSBYAGE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullQuoteRater::rateReserveByRoute(const EmeaHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_QUOTE.RESERVEBYROUTE", 0.95);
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

double EmeaHullQuoteRater::rateBrokerageByRoute(const EmeaHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_QUOTE.BROKERAGEBYROUTE", 0.95);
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

double EmeaHullQuoteRater::rateDiscountForPeril(const EmeaHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_QUOTE.DISCOUNTFORPERIL", 1.00);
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
