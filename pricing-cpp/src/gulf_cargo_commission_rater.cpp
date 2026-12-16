// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoCommissionRater::GulfCargoCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo commission");
    }
}

double GulfCargoCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoCommissionRater::baseRate(const GulfCargoCommissionInput& in) const {
    const double rate = lookup("GULF_CARGO_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfCargoCommissionRater::validate(const GulfCargoCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double GulfCargoCommissionRater::rateDiscount(const GulfCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COMMISSION.DISCOUNT", 1.10);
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

double GulfCargoCommissionRater::rateDiscountByAge(const GulfCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COMMISSION.DISCOUNTBYAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCommissionRater::rateLevyForTerm(const GulfCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COMMISSION.LEVYFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCommissionRater::rateBrokerageByAge(const GulfCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COMMISSION.BROKERAGEBYAGE", 0.95);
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

double GulfCargoCommissionRater::rateDiscountForPeril(const GulfCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COMMISSION.DISCOUNTFORPERIL", 1.00);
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

double GulfCargoCommissionRater::rateDiscountByRoute(const GulfCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COMMISSION.DISCOUNTBYROUTE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCommissionRater::rateLoadingByAge(const GulfCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COMMISSION.LOADINGBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCommissionRater::rateLoadingByRoute(const GulfCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_COMMISSION.LOADINGBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
