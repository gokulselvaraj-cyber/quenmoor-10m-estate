// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetRecoveryRater::GulfFleetRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet recovery");
    }
}

double GulfFleetRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetRecoveryRater::baseRate(const GulfFleetRecoveryInput& in) const {
    const double rate = lookup("GULF_FLEET_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfFleetRecoveryRater::validate(const GulfFleetRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double GulfFleetRecoveryRater::rateExcessByClass(const GulfFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RECOVERY.EXCESSBYCLASS", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetRecoveryRater::rateSurchargeByRoute(const GulfFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RECOVERY.SURCHARGEBYROUTE", 1.25);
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

double GulfFleetRecoveryRater::rateReserveForPeril(const GulfFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RECOVERY.RESERVEFORPERIL", 0.85);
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

double GulfFleetRecoveryRater::rateLevyByClass(const GulfFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RECOVERY.LEVYBYCLASS", 0.85);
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

double GulfFleetRecoveryRater::rateCommissionByClass(const GulfFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RECOVERY.COMMISSIONBYCLASS", 1.10);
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

double GulfFleetRecoveryRater::rateSurcharge(const GulfFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RECOVERY.SURCHARGE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetRecoveryRater::rateExcessForTerm(const GulfFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RECOVERY.EXCESSFORTERM", 1.25);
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

double GulfFleetRecoveryRater::rateLoadingByAge(const GulfFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RECOVERY.LOADINGBYAGE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetRecoveryRater::rateBrokerageByClass(const GulfFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RECOVERY.BROKERAGEBYCLASS", 1.10);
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

double GulfFleetRecoveryRater::rateExcessByRoute(const GulfFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RECOVERY.EXCESSBYROUTE", 1.00);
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
