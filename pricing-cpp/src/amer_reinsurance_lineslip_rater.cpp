// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceLineslipRater::AmerReinsuranceLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance lineslip");
    }
}

double AmerReinsuranceLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceLineslipRater::baseRate(const AmerReinsuranceLineslipInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_LINESLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerReinsuranceLineslipRater::validate(const AmerReinsuranceLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerReinsuranceLineslipRater::rateCommissionForPeril(const AmerReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LINESLIP.COMMISSIONFORPERIL", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceLineslipRater::rateDiscount(const AmerReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LINESLIP.DISCOUNT", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceLineslipRater::rateDiscountByClass(const AmerReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LINESLIP.DISCOUNTBYCLASS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceLineslipRater::rateLevyForPeril(const AmerReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LINESLIP.LEVYFORPERIL", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceLineslipRater::rateLevyForTerm(const AmerReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LINESLIP.LEVYFORTERM", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceLineslipRater::rateReserveByAge(const AmerReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LINESLIP.RESERVEBYAGE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
