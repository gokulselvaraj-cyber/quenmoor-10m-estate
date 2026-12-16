// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityRecoveryRater::AmerLiabilityRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability recovery");
    }
}

double AmerLiabilityRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityRecoveryRater::baseRate(const AmerLiabilityRecoveryInput& in) const {
    const double rate = lookup("AMER_LIABILITY_RECOVERY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerLiabilityRecoveryRater::validate(const AmerLiabilityRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerLiabilityRecoveryRater::rateCommissionByAge(const AmerLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RECOVERY.COMMISSIONBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRecoveryRater::rateLoadingForPeril(const AmerLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RECOVERY.LOADINGFORPERIL", 0.85);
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

double AmerLiabilityRecoveryRater::rateCommission(const AmerLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RECOVERY.COMMISSION", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRecoveryRater::rateExcessByClass(const AmerLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RECOVERY.EXCESSBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRecoveryRater::rateLevyForTerm(const AmerLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RECOVERY.LEVYFORTERM", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRecoveryRater::rateSurchargeForPeril(const AmerLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RECOVERY.SURCHARGEFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
