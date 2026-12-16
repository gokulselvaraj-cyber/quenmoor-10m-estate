// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitQuoteRater::EmeaTransitQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit quote");
    }
}

double EmeaTransitQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitQuoteRater::baseRate(const EmeaTransitQuoteInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaTransitQuoteRater::validate(const EmeaTransitQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaTransitQuoteRater::rateReserveForTerm(const EmeaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_QUOTE.RESERVEFORTERM", 0.95);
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

double EmeaTransitQuoteRater::rateLoading(const EmeaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_QUOTE.LOADING", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitQuoteRater::rateReserve(const EmeaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_QUOTE.RESERVE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitQuoteRater::rateSurchargeByRoute(const EmeaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_QUOTE.SURCHARGEBYROUTE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitQuoteRater::rateExcessForPeril(const EmeaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_QUOTE.EXCESSFORPERIL", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitQuoteRater::rateSurcharge(const EmeaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_QUOTE.SURCHARGE", 0.85);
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

double EmeaTransitQuoteRater::rateSurchargeByAge(const EmeaTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_QUOTE.SURCHARGEBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
