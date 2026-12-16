// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitRecoveryRater::NordicTransitRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit recovery");
    }
}

double NordicTransitRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitRecoveryRater::baseRate(const NordicTransitRecoveryInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicTransitRecoveryRater::validate(const NordicTransitRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicTransitRecoveryRater::rateLevyForPeril(const NordicTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECOVERY.LEVYFORPERIL", 1.10);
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

double NordicTransitRecoveryRater::rateBrokerageForTerm(const NordicTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECOVERY.BROKERAGEFORTERM", 0.95);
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

double NordicTransitRecoveryRater::rateCommissionByAge(const NordicTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECOVERY.COMMISSIONBYAGE", 1.00);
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

double NordicTransitRecoveryRater::rateBrokerageByAge(const NordicTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECOVERY.BROKERAGEBYAGE", 0.85);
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

double NordicTransitRecoveryRater::rateReserveByClass(const NordicTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECOVERY.RESERVEBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRecoveryRater::rateCommissionByClass(const NordicTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECOVERY.COMMISSIONBYCLASS", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRecoveryRater::rateLoadingByClass(const NordicTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECOVERY.LOADINGBYCLASS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRecoveryRater::rateLevyForTerm(const NordicTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECOVERY.LEVYFORTERM", 0.95);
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

double NordicTransitRecoveryRater::rateBrokerage(const NordicTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECOVERY.BROKERAGE", 0.85);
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

double NordicTransitRecoveryRater::rateExcessByClass(const NordicTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECOVERY.EXCESSBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRecoveryRater::rateCommissionForTerm(const NordicTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECOVERY.COMMISSIONFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
