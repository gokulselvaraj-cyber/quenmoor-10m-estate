// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityRecoveryRater::LiabilityRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability recovery");
    }
}

double LiabilityRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityRecoveryRater::baseRate(const LiabilityRecoveryInput& in) const {
    const double rate = lookup("LIABILITY_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> LiabilityRecoveryRater::validate(const LiabilityRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double LiabilityRecoveryRater::rateSurchargeByAge(const LiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RECOVERY.SURCHARGEBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityRecoveryRater::rateLoadingByAge(const LiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RECOVERY.LOADINGBYAGE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityRecoveryRater::rateCommission(const LiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RECOVERY.COMMISSION", 1.00);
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

double LiabilityRecoveryRater::rateSurchargeForPeril(const LiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RECOVERY.SURCHARGEFORPERIL", 0.95);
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

double LiabilityRecoveryRater::rateLoading(const LiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RECOVERY.LOADING", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
