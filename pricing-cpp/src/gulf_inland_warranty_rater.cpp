// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandWarrantyRater::GulfInlandWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland warranty");
    }
}

double GulfInlandWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandWarrantyRater::baseRate(const GulfInlandWarrantyInput& in) const {
    const double rate = lookup("GULF_INLAND_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfInlandWarrantyRater::validate(const GulfInlandWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double GulfInlandWarrantyRater::rateLoadingByAge(const GulfInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_WARRANTY.LOADINGBYAGE", 0.85);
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

double GulfInlandWarrantyRater::rateReserveByAge(const GulfInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_WARRANTY.RESERVEBYAGE", 1.25);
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

double GulfInlandWarrantyRater::rateLevyByClass(const GulfInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_WARRANTY.LEVYBYCLASS", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandWarrantyRater::rateDiscountByAge(const GulfInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_WARRANTY.DISCOUNTBYAGE", 0.85);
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

double GulfInlandWarrantyRater::rateDiscountByRoute(const GulfInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_WARRANTY.DISCOUNTBYROUTE", 1.00);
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

double GulfInlandWarrantyRater::rateSurcharge(const GulfInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_WARRANTY.SURCHARGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandWarrantyRater::rateLevyForTerm(const GulfInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_WARRANTY.LEVYFORTERM", 1.00);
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

double GulfInlandWarrantyRater::rateReserve(const GulfInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_WARRANTY.RESERVE", 0.85);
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

}  // namespace qnm::pricing
