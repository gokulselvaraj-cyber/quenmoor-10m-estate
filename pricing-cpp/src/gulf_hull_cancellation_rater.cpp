// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullCancellationRater::GulfHullCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull cancellation");
    }
}

double GulfHullCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullCancellationRater::baseRate(const GulfHullCancellationInput& in) const {
    const double rate = lookup("GULF_HULL_CANCELLATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfHullCancellationRater::validate(const GulfHullCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double GulfHullCancellationRater::rateSurchargeByClass(const GulfHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CANCELLATION.SURCHARGEBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCancellationRater::rateDiscountByAge(const GulfHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CANCELLATION.DISCOUNTBYAGE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCancellationRater::rateCommissionForPeril(const GulfHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CANCELLATION.COMMISSIONFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCancellationRater::rateCommissionByClass(const GulfHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CANCELLATION.COMMISSIONBYCLASS", 0.85);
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

double GulfHullCancellationRater::rateLoadingForPeril(const GulfHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CANCELLATION.LOADINGFORPERIL", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCancellationRater::rateLoadingByAge(const GulfHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CANCELLATION.LOADINGBYAGE", 1.10);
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

}  // namespace qnm::pricing
