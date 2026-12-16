// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetRecoveryRater::NordicFleetRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet recovery");
    }
}

double NordicFleetRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetRecoveryRater::baseRate(const NordicFleetRecoveryInput& in) const {
    const double rate = lookup("NORDIC_FLEET_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicFleetRecoveryRater::validate(const NordicFleetRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicFleetRecoveryRater::rateCommissionForTerm(const NordicFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECOVERY.COMMISSIONFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetRecoveryRater::rateLevy(const NordicFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECOVERY.LEVY", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetRecoveryRater::rateLevyForTerm(const NordicFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECOVERY.LEVYFORTERM", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetRecoveryRater::rateLoadingByRoute(const NordicFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECOVERY.LOADINGBYROUTE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetRecoveryRater::rateBrokerageForPeril(const NordicFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECOVERY.BROKERAGEFORPERIL", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetRecoveryRater::rateReserve(const NordicFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECOVERY.RESERVE", 0.85);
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

double NordicFleetRecoveryRater::rateCommissionForPeril(const NordicFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECOVERY.COMMISSIONFORPERIL", 1.25);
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

double NordicFleetRecoveryRater::rateLoading(const NordicFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECOVERY.LOADING", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
