// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStoragePolicyRater::IberiaStoragePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage policy");
    }
}

double IberiaStoragePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStoragePolicyRater::baseRate(const IberiaStoragePolicyInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_POLICY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> IberiaStoragePolicyRater::validate(const IberiaStoragePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double IberiaStoragePolicyRater::rateSurchargeByRoute(const IberiaStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_POLICY.SURCHARGEBYROUTE", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStoragePolicyRater::rateDiscountByAge(const IberiaStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_POLICY.DISCOUNTBYAGE", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStoragePolicyRater::rateCommissionByRoute(const IberiaStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_POLICY.COMMISSIONBYROUTE", 0.95);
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

double IberiaStoragePolicyRater::rateReserveForTerm(const IberiaStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_POLICY.RESERVEFORTERM", 0.95);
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

}  // namespace qnm::pricing
