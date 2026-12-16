// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStoragePolicyRater::GulfStoragePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage policy");
    }
}

double GulfStoragePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStoragePolicyRater::baseRate(const GulfStoragePolicyInput& in) const {
    const double rate = lookup("GULF_STORAGE_POLICY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfStoragePolicyRater::validate(const GulfStoragePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double GulfStoragePolicyRater::rateLoadingForTerm(const GulfStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_POLICY.LOADINGFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStoragePolicyRater::rateExcessByClass(const GulfStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_POLICY.EXCESSBYCLASS", 0.95);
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

double GulfStoragePolicyRater::rateLoading(const GulfStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_POLICY.LOADING", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStoragePolicyRater::rateDiscountForPeril(const GulfStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_POLICY.DISCOUNTFORPERIL", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStoragePolicyRater::rateBrokerageByClass(const GulfStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_POLICY.BROKERAGEBYCLASS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStoragePolicyRater::rateSurchargeByAge(const GulfStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_POLICY.SURCHARGEBYAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStoragePolicyRater::rateReserve(const GulfStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_POLICY.RESERVE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStoragePolicyRater::rateExcessForPeril(const GulfStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_POLICY.EXCESSFORPERIL", 1.00);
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

double GulfStoragePolicyRater::rateCommissionByAge(const GulfStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_POLICY.COMMISSIONBYAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStoragePolicyRater::rateReserveForTerm(const GulfStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_POLICY.RESERVEFORTERM", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
