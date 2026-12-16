// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullRenewalRater::NordicHullRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull renewal");
    }
}

double NordicHullRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullRenewalRater::baseRate(const NordicHullRenewalInput& in) const {
    const double rate = lookup("NORDIC_HULL_RENEWAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicHullRenewalRater::validate(const NordicHullRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double NordicHullRenewalRater::rateLoadingForPeril(const NordicHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RENEWAL.LOADINGFORPERIL", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRenewalRater::rateLevyForTerm(const NordicHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RENEWAL.LEVYFORTERM", 1.10);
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

double NordicHullRenewalRater::rateCommissionByRoute(const NordicHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RENEWAL.COMMISSIONBYROUTE", 1.25);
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

double NordicHullRenewalRater::rateLoadingForTerm(const NordicHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RENEWAL.LOADINGFORTERM", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRenewalRater::rateDiscountForTerm(const NordicHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RENEWAL.DISCOUNTFORTERM", 0.95);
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

double NordicHullRenewalRater::rateDiscount(const NordicHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RENEWAL.DISCOUNT", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRenewalRater::rateLevyByClass(const NordicHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RENEWAL.LEVYBYCLASS", 1.00);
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

double NordicHullRenewalRater::rateLevy(const NordicHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RENEWAL.LEVY", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
