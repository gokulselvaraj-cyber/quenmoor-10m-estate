// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineQuoteRater::EmeaMarineQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine quote");
    }
}

double EmeaMarineQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineQuoteRater::baseRate(const EmeaMarineQuoteInput& in) const {
    const double rate = lookup("EMEA_MARINE_QUOTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaMarineQuoteRater::validate(const EmeaMarineQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaMarineQuoteRater::rateSurchargeByRoute(const EmeaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_QUOTE.SURCHARGEBYROUTE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineQuoteRater::rateBrokerageForTerm(const EmeaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_QUOTE.BROKERAGEFORTERM", 1.00);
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

double EmeaMarineQuoteRater::rateBrokerageForPeril(const EmeaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_QUOTE.BROKERAGEFORPERIL", 1.25);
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

double EmeaMarineQuoteRater::rateReserveForPeril(const EmeaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_QUOTE.RESERVEFORPERIL", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineQuoteRater::rateLoadingByRoute(const EmeaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_QUOTE.LOADINGBYROUTE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineQuoteRater::rateExcessByClass(const EmeaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_QUOTE.EXCESSBYCLASS", 1.10);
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

double EmeaMarineQuoteRater::rateDiscountByClass(const EmeaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_QUOTE.DISCOUNTBYCLASS", 1.10);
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

double EmeaMarineQuoteRater::rateLevyByAge(const EmeaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_QUOTE.LEVYBYAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineQuoteRater::rateLoadingForPeril(const EmeaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_QUOTE.LOADINGFORPERIL", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineQuoteRater::rateSurchargeForPeril(const EmeaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_QUOTE.SURCHARGEFORPERIL", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineQuoteRater::rateDiscountByRoute(const EmeaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_QUOTE.DISCOUNTBYROUTE", 0.95);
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
