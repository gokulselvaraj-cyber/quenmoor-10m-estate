// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStoragePolicyRater::ApacStoragePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage policy");
    }
}

double ApacStoragePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStoragePolicyRater::baseRate(const ApacStoragePolicyInput& in) const {
    const double rate = lookup("APAC_STORAGE_POLICY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacStoragePolicyRater::validate(const ApacStoragePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacStoragePolicyRater::rateLevyForPeril(const ApacStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_POLICY.LEVYFORPERIL", 1.10);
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

double ApacStoragePolicyRater::rateLevyForTerm(const ApacStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_POLICY.LEVYFORTERM", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePolicyRater::rateDiscountForPeril(const ApacStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_POLICY.DISCOUNTFORPERIL", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePolicyRater::rateSurchargeByClass(const ApacStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_POLICY.SURCHARGEBYCLASS", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePolicyRater::rateReserveByRoute(const ApacStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_POLICY.RESERVEBYROUTE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
