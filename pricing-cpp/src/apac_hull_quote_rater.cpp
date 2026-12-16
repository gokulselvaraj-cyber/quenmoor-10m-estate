// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullQuoteRater::ApacHullQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull quote");
    }
}

double ApacHullQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullQuoteRater::baseRate(const ApacHullQuoteInput& in) const {
    const double rate = lookup("APAC_HULL_QUOTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacHullQuoteRater::validate(const ApacHullQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacHullQuoteRater::rateReserveForPeril(const ApacHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_QUOTE.RESERVEFORPERIL", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullQuoteRater::rateReserve(const ApacHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_QUOTE.RESERVE", 1.25);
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

double ApacHullQuoteRater::rateDiscountForPeril(const ApacHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_QUOTE.DISCOUNTFORPERIL", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullQuoteRater::rateDiscount(const ApacHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_QUOTE.DISCOUNT", 0.95);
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

double ApacHullQuoteRater::rateExcessByClass(const ApacHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_QUOTE.EXCESSBYCLASS", 0.85);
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

double ApacHullQuoteRater::rateLevyByAge(const ApacHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_QUOTE.LEVYBYAGE", 1.00);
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

}  // namespace qnm::pricing
