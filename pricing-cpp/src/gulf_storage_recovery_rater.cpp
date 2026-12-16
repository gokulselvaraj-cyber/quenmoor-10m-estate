// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageRecoveryRater::GulfStorageRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage recovery");
    }
}

double GulfStorageRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageRecoveryRater::baseRate(const GulfStorageRecoveryInput& in) const {
    const double rate = lookup("GULF_STORAGE_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfStorageRecoveryRater::validate(const GulfStorageRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double GulfStorageRecoveryRater::rateExcessByRoute(const GulfStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECOVERY.EXCESSBYROUTE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRecoveryRater::rateBrokerageForPeril(const GulfStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECOVERY.BROKERAGEFORPERIL", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRecoveryRater::rateCommissionByRoute(const GulfStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECOVERY.COMMISSIONBYROUTE", 1.00);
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

double GulfStorageRecoveryRater::rateDiscount(const GulfStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECOVERY.DISCOUNT", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRecoveryRater::rateCommissionByAge(const GulfStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECOVERY.COMMISSIONBYAGE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRecoveryRater::rateReserveForTerm(const GulfStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECOVERY.RESERVEFORTERM", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRecoveryRater::rateLevyForPeril(const GulfStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECOVERY.LEVYFORPERIL", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRecoveryRater::rateExcessByClass(const GulfStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECOVERY.EXCESSBYCLASS", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
