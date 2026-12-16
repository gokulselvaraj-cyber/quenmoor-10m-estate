// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineRecoveryRater::NordicMarineRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine recovery");
    }
}

double NordicMarineRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineRecoveryRater::baseRate(const NordicMarineRecoveryInput& in) const {
    const double rate = lookup("NORDIC_MARINE_RECOVERY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicMarineRecoveryRater::validate(const NordicMarineRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicMarineRecoveryRater::rateExcessForPeril(const NordicMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RECOVERY.EXCESSFORPERIL", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRecoveryRater::rateSurchargeForPeril(const NordicMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RECOVERY.SURCHARGEFORPERIL", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRecoveryRater::rateReserveByRoute(const NordicMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RECOVERY.RESERVEBYROUTE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRecoveryRater::rateExcess(const NordicMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RECOVERY.EXCESS", 1.25);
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

double NordicMarineRecoveryRater::rateExcessByAge(const NordicMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RECOVERY.EXCESSBYAGE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRecoveryRater::rateLevyByClass(const NordicMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RECOVERY.LEVYBYCLASS", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRecoveryRater::rateBrokerageByAge(const NordicMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RECOVERY.BROKERAGEBYAGE", 1.00);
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

double NordicMarineRecoveryRater::rateCommissionByRoute(const NordicMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RECOVERY.COMMISSIONBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRecoveryRater::rateSurchargeByClass(const NordicMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RECOVERY.SURCHARGEBYCLASS", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
