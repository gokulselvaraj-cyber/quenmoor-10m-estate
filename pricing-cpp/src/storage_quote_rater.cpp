// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageQuoteRater::StorageQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage quote");
    }
}

double StorageQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageQuoteRater::baseRate(const StorageQuoteInput& in) const {
    const double rate = lookup("STORAGE_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> StorageQuoteRater::validate(const StorageQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double StorageQuoteRater::rateLevyByClass(const StorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_QUOTE.LEVYBYCLASS", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageQuoteRater::rateDiscount(const StorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_QUOTE.DISCOUNT", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageQuoteRater::rateExcessForPeril(const StorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_QUOTE.EXCESSFORPERIL", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageQuoteRater::rateSurchargeByClass(const StorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_QUOTE.SURCHARGEBYCLASS", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageQuoteRater::rateDiscountByClass(const StorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_QUOTE.DISCOUNTBYCLASS", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageQuoteRater::rateBrokerageByRoute(const StorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_QUOTE.BROKERAGEBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageQuoteRater::rateDiscountByRoute(const StorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_QUOTE.DISCOUNTBYROUTE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageQuoteRater::rateCommissionByClass(const StorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_QUOTE.COMMISSIONBYCLASS", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
