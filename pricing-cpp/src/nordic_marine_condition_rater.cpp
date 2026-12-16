// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineConditionRater::NordicMarineConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine condition");
    }
}

double NordicMarineConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineConditionRater::baseRate(const NordicMarineConditionInput& in) const {
    const double rate = lookup("NORDIC_MARINE_CONDITION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicMarineConditionRater::validate(const NordicMarineConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicMarineConditionRater::rateLoadingByClass(const NordicMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONDITION.LOADINGBYCLASS", 0.95);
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

double NordicMarineConditionRater::rateExcessForTerm(const NordicMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONDITION.EXCESSFORTERM", 0.95);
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

double NordicMarineConditionRater::rateLevyForTerm(const NordicMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONDITION.LEVYFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineConditionRater::rateBrokerageByAge(const NordicMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONDITION.BROKERAGEBYAGE", 1.00);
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

double NordicMarineConditionRater::rateLoadingByAge(const NordicMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONDITION.LOADINGBYAGE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineConditionRater::rateLoadingForTerm(const NordicMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONDITION.LOADINGFORTERM", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineConditionRater::rateDiscountByClass(const NordicMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONDITION.DISCOUNTBYCLASS", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineConditionRater::rateSurchargeByClass(const NordicMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONDITION.SURCHARGEBYCLASS", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineConditionRater::rateLevy(const NordicMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONDITION.LEVY", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineConditionRater::rateSurchargeByAge(const NordicMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONDITION.SURCHARGEBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineConditionRater::rateExcessByClass(const NordicMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONDITION.EXCESSBYCLASS", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineConditionRater::rateReserveByAge(const NordicMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONDITION.RESERVEBYAGE", 1.10);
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

}  // namespace qnm::pricing
