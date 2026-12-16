// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageRecoveryRater::NordicStorageRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage recovery");
    }
}

double NordicStorageRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageRecoveryRater::baseRate(const NordicStorageRecoveryInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicStorageRecoveryRater::validate(const NordicStorageRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicStorageRecoveryRater::rateReserve(const NordicStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RECOVERY.RESERVE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRecoveryRater::rateSurchargeByAge(const NordicStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RECOVERY.SURCHARGEBYAGE", 0.95);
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

double NordicStorageRecoveryRater::rateExcessForTerm(const NordicStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RECOVERY.EXCESSFORTERM", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRecoveryRater::rateReserveByRoute(const NordicStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RECOVERY.RESERVEBYROUTE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRecoveryRater::rateDiscountByAge(const NordicStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RECOVERY.DISCOUNTBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRecoveryRater::rateExcessByRoute(const NordicStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RECOVERY.EXCESSBYROUTE", 0.95);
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

double NordicStorageRecoveryRater::rateBrokerageByClass(const NordicStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RECOVERY.BROKERAGEBYCLASS", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
