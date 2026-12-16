// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageRecoveryRater::StorageRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage recovery");
    }
}

double StorageRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageRecoveryRater::baseRate(const StorageRecoveryInput& in) const {
    const double rate = lookup("STORAGE_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> StorageRecoveryRater::validate(const StorageRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double StorageRecoveryRater::rateSurchargeByAge(const StorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECOVERY.SURCHARGEBYAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageRecoveryRater::rateReserveByClass(const StorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECOVERY.RESERVEBYCLASS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageRecoveryRater::rateBrokerageForPeril(const StorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECOVERY.BROKERAGEFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageRecoveryRater::rateCommissionForPeril(const StorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECOVERY.COMMISSIONFORPERIL", 1.10);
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

double StorageRecoveryRater::rateExcessForPeril(const StorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECOVERY.EXCESSFORPERIL", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageRecoveryRater::rateDiscount(const StorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECOVERY.DISCOUNT", 0.95);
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
