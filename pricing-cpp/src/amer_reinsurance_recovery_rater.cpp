// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceRecoveryRater::AmerReinsuranceRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance recovery");
    }
}

double AmerReinsuranceRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceRecoveryRater::baseRate(const AmerReinsuranceRecoveryInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerReinsuranceRecoveryRater::validate(const AmerReinsuranceRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerReinsuranceRecoveryRater::rateDiscountByAge(const AmerReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RECOVERY.DISCOUNTBYAGE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceRecoveryRater::rateReserveForPeril(const AmerReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RECOVERY.RESERVEFORPERIL", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceRecoveryRater::rateDiscountForTerm(const AmerReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RECOVERY.DISCOUNTFORTERM", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceRecoveryRater::rateSurchargeByClass(const AmerReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RECOVERY.SURCHARGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
