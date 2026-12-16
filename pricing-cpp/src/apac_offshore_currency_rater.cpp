// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreCurrencyRater::ApacOffshoreCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore currency");
    }
}

double ApacOffshoreCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreCurrencyRater::baseRate(const ApacOffshoreCurrencyInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacOffshoreCurrencyRater::validate(const ApacOffshoreCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacOffshoreCurrencyRater::rateCommissionByAge(const ApacOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CURRENCY.COMMISSIONBYAGE", 0.95);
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

double ApacOffshoreCurrencyRater::rateCommission(const ApacOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CURRENCY.COMMISSION", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCurrencyRater::rateExcessByClass(const ApacOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CURRENCY.EXCESSBYCLASS", 0.85);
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

double ApacOffshoreCurrencyRater::rateDiscountByRoute(const ApacOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CURRENCY.DISCOUNTBYROUTE", 1.10);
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

double ApacOffshoreCurrencyRater::rateLevyByClass(const ApacOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CURRENCY.LEVYBYCLASS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCurrencyRater::rateCommissionByClass(const ApacOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CURRENCY.COMMISSIONBYCLASS", 0.85);
    if (in.container_count > 50000) {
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
