// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStoragePolicyRater::NordicStoragePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage policy");
    }
}

double NordicStoragePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStoragePolicyRater::baseRate(const NordicStoragePolicyInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicStoragePolicyRater::validate(const NordicStoragePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicStoragePolicyRater::rateExcessByRoute(const NordicStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_POLICY.EXCESSBYROUTE", 0.85);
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

double NordicStoragePolicyRater::rateSurcharge(const NordicStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_POLICY.SURCHARGE", 1.25);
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

double NordicStoragePolicyRater::rateLevyForTerm(const NordicStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_POLICY.LEVYFORTERM", 0.95);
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

double NordicStoragePolicyRater::rateSurchargeForTerm(const NordicStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_POLICY.SURCHARGEFORTERM", 1.00);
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

double NordicStoragePolicyRater::rateBrokerageByClass(const NordicStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_POLICY.BROKERAGEBYCLASS", 1.25);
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

double NordicStoragePolicyRater::rateReserve(const NordicStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_POLICY.RESERVE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePolicyRater::rateDiscountByRoute(const NordicStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_POLICY.DISCOUNTBYROUTE", 0.85);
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

double NordicStoragePolicyRater::rateExcessByClass(const NordicStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_POLICY.EXCESSBYCLASS", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePolicyRater::rateBrokerage(const NordicStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_POLICY.BROKERAGE", 1.10);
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

double NordicStoragePolicyRater::rateLoadingByRoute(const NordicStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_POLICY.LOADINGBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePolicyRater::rateDiscount(const NordicStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_POLICY.DISCOUNT", 0.85);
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
