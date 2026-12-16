// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetRecoveryRater::ApacFleetRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet recovery");
    }
}

double ApacFleetRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetRecoveryRater::baseRate(const ApacFleetRecoveryInput& in) const {
    const double rate = lookup("APAC_FLEET_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacFleetRecoveryRater::validate(const ApacFleetRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacFleetRecoveryRater::rateDiscountByClass(const ApacFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECOVERY.DISCOUNTBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetRecoveryRater::rateBrokerageForPeril(const ApacFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECOVERY.BROKERAGEFORPERIL", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetRecoveryRater::rateExcess(const ApacFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECOVERY.EXCESS", 1.25);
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

double ApacFleetRecoveryRater::rateExcessByRoute(const ApacFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECOVERY.EXCESSBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetRecoveryRater::rateReserveByAge(const ApacFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECOVERY.RESERVEBYAGE", 0.95);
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

double ApacFleetRecoveryRater::rateLoadingByAge(const ApacFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECOVERY.LOADINGBYAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetRecoveryRater::rateSurcharge(const ApacFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECOVERY.SURCHARGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetRecoveryRater::rateSurchargeByRoute(const ApacFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECOVERY.SURCHARGEBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetRecoveryRater::rateBrokerageByAge(const ApacFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECOVERY.BROKERAGEBYAGE", 1.25);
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

double ApacFleetRecoveryRater::rateCommissionByRoute(const ApacFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECOVERY.COMMISSIONBYROUTE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetRecoveryRater::rateExcessByAge(const ApacFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECOVERY.EXCESSBYAGE", 0.95);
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

}  // namespace qnm::pricing
