// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityQuoteRater::LiabilityQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability quote");
    }
}

double LiabilityQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityQuoteRater::baseRate(const LiabilityQuoteInput& in) const {
    const double rate = lookup("LIABILITY_QUOTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> LiabilityQuoteRater::validate(const LiabilityQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double LiabilityQuoteRater::rateCommission(const LiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_QUOTE.COMMISSION", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityQuoteRater::rateDiscount(const LiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_QUOTE.DISCOUNT", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityQuoteRater::rateLevyByClass(const LiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_QUOTE.LEVYBYCLASS", 0.85);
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

double LiabilityQuoteRater::rateDiscountByRoute(const LiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_QUOTE.DISCOUNTBYROUTE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityQuoteRater::rateSurchargeByAge(const LiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_QUOTE.SURCHARGEBYAGE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityQuoteRater::rateCommissionByRoute(const LiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_QUOTE.COMMISSIONBYROUTE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
