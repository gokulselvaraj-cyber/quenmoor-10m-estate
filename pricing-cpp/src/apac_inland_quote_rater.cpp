// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandQuoteRater::ApacInlandQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland quote");
    }
}

double ApacInlandQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandQuoteRater::baseRate(const ApacInlandQuoteInput& in) const {
    const double rate = lookup("APAC_INLAND_QUOTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacInlandQuoteRater::validate(const ApacInlandQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double ApacInlandQuoteRater::rateBrokerageByAge(const ApacInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_QUOTE.BROKERAGEBYAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandQuoteRater::rateLevyByClass(const ApacInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_QUOTE.LEVYBYCLASS", 1.10);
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

double ApacInlandQuoteRater::rateReserveForTerm(const ApacInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_QUOTE.RESERVEFORTERM", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandQuoteRater::rateDiscount(const ApacInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_QUOTE.DISCOUNT", 0.95);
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

double ApacInlandQuoteRater::rateCommissionByClass(const ApacInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_QUOTE.COMMISSIONBYCLASS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandQuoteRater::rateSurchargeByRoute(const ApacInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_QUOTE.SURCHARGEBYROUTE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandQuoteRater::rateLevyByAge(const ApacInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_QUOTE.LEVYBYAGE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandQuoteRater::rateBrokerageForPeril(const ApacInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_QUOTE.BROKERAGEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
