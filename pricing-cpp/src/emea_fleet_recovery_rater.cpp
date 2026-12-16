// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetRecoveryRater::EmeaFleetRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet recovery");
    }
}

double EmeaFleetRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetRecoveryRater::baseRate(const EmeaFleetRecoveryInput& in) const {
    const double rate = lookup("EMEA_FLEET_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaFleetRecoveryRater::validate(const EmeaFleetRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double EmeaFleetRecoveryRater::rateBrokerageByRoute(const EmeaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECOVERY.BROKERAGEBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRecoveryRater::rateCommissionForTerm(const EmeaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECOVERY.COMMISSIONFORTERM", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRecoveryRater::rateDiscountByAge(const EmeaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECOVERY.DISCOUNTBYAGE", 1.00);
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

double EmeaFleetRecoveryRater::rateCommissionForPeril(const EmeaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECOVERY.COMMISSIONFORPERIL", 0.85);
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

double EmeaFleetRecoveryRater::rateBrokerageByClass(const EmeaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECOVERY.BROKERAGEBYCLASS", 1.00);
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

double EmeaFleetRecoveryRater::rateReserve(const EmeaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECOVERY.RESERVE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRecoveryRater::rateDiscountByClass(const EmeaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECOVERY.DISCOUNTBYCLASS", 1.00);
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

double EmeaFleetRecoveryRater::rateLevyByAge(const EmeaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RECOVERY.LEVYBYAGE", 0.85);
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

}  // namespace qnm::pricing
