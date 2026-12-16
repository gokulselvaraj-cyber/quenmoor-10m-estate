// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerRecoveryRater::IberiaBrokerRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker recovery");
    }
}

double IberiaBrokerRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerRecoveryRater::baseRate(const IberiaBrokerRecoveryInput& in) const {
    const double rate = lookup("IBERIA_BROKER_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaBrokerRecoveryRater::validate(const IberiaBrokerRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaBrokerRecoveryRater::rateCommission(const IberiaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RECOVERY.COMMISSION", 1.25);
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

double IberiaBrokerRecoveryRater::rateExcessByClass(const IberiaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RECOVERY.EXCESSBYCLASS", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerRecoveryRater::rateLevyByRoute(const IberiaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RECOVERY.LEVYBYROUTE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerRecoveryRater::rateSurchargeForPeril(const IberiaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RECOVERY.SURCHARGEFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerRecoveryRater::rateCommissionByClass(const IberiaBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RECOVERY.COMMISSIONBYCLASS", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
