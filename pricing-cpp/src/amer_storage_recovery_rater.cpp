// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageRecoveryRater::AmerStorageRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage recovery");
    }
}

double AmerStorageRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageRecoveryRater::baseRate(const AmerStorageRecoveryInput& in) const {
    const double rate = lookup("AMER_STORAGE_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerStorageRecoveryRater::validate(const AmerStorageRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerStorageRecoveryRater::rateDiscountForTerm(const AmerStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECOVERY.DISCOUNTFORTERM", 1.00);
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

double AmerStorageRecoveryRater::rateReserveByRoute(const AmerStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECOVERY.RESERVEBYROUTE", 1.10);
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

double AmerStorageRecoveryRater::rateLoadingByClass(const AmerStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECOVERY.LOADINGBYCLASS", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRecoveryRater::rateReserveByClass(const AmerStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECOVERY.RESERVEBYCLASS", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRecoveryRater::rateExcessByClass(const AmerStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECOVERY.EXCESSBYCLASS", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRecoveryRater::rateExcessByRoute(const AmerStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECOVERY.EXCESSBYROUTE", 0.95);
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

double AmerStorageRecoveryRater::rateLevy(const AmerStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECOVERY.LEVY", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRecoveryRater::rateLevyForPeril(const AmerStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECOVERY.LEVYFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRecoveryRater::rateExcessForPeril(const AmerStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECOVERY.EXCESSFORPERIL", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRecoveryRater::rateLoading(const AmerStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECOVERY.LOADING", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRecoveryRater::rateLoadingForTerm(const AmerStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECOVERY.LOADINGFORTERM", 1.25);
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

double AmerStorageRecoveryRater::rateCommissionByRoute(const AmerStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECOVERY.COMMISSIONBYROUTE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRecoveryRater::rateReserveByAge(const AmerStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECOVERY.RESERVEBYAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
