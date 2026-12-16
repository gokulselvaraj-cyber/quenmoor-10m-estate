// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetConditionRater::NordicFleetConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet condition");
    }
}

double NordicFleetConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetConditionRater::baseRate(const NordicFleetConditionInput& in) const {
    const double rate = lookup("NORDIC_FLEET_CONDITION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> NordicFleetConditionRater::validate(const NordicFleetConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double NordicFleetConditionRater::rateLoadingByClass(const NordicFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CONDITION.LOADINGBYCLASS", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetConditionRater::rateReserveForPeril(const NordicFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CONDITION.RESERVEFORPERIL", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetConditionRater::rateLevyByAge(const NordicFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CONDITION.LEVYBYAGE", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetConditionRater::rateLoadingForPeril(const NordicFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CONDITION.LOADINGFORPERIL", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetConditionRater::rateReserveByAge(const NordicFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CONDITION.RESERVEBYAGE", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetConditionRater::rateExcessForTerm(const NordicFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CONDITION.EXCESSFORTERM", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
