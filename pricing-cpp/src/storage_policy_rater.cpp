// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StoragePolicyRater::StoragePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage policy");
    }
}

double StoragePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StoragePolicyRater::baseRate(const StoragePolicyInput& in) const {
    const double rate = lookup("STORAGE_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> StoragePolicyRater::validate(const StoragePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double StoragePolicyRater::rateCommissionForPeril(const StoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_POLICY.COMMISSIONFORPERIL", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePolicyRater::rateLevyByClass(const StoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_POLICY.LEVYBYCLASS", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePolicyRater::rateReserveForTerm(const StoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_POLICY.RESERVEFORTERM", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePolicyRater::rateReserve(const StoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_POLICY.RESERVE", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePolicyRater::rateCommissionByClass(const StoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_POLICY.COMMISSIONBYCLASS", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePolicyRater::rateDiscountByRoute(const StoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_POLICY.DISCOUNTBYROUTE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
