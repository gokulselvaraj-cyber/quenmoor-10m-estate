// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetBinderRater::EmeaFleetBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet binder");
    }
}

double EmeaFleetBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetBinderRater::baseRate(const EmeaFleetBinderInput& in) const {
    const double rate = lookup("EMEA_FLEET_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaFleetBinderRater::validate(const EmeaFleetBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaFleetBinderRater::rateExcessByClass(const EmeaFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_BINDER.EXCESSBYCLASS", 1.10);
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

double EmeaFleetBinderRater::rateBrokerageByClass(const EmeaFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_BINDER.BROKERAGEBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetBinderRater::rateLevyByClass(const EmeaFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_BINDER.LEVYBYCLASS", 0.85);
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

double EmeaFleetBinderRater::rateLoadingForPeril(const EmeaFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_BINDER.LOADINGFORPERIL", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetBinderRater::rateCommission(const EmeaFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_BINDER.COMMISSION", 1.10);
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

double EmeaFleetBinderRater::rateLoadingByClass(const EmeaFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_BINDER.LOADINGBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetBinderRater::rateLevy(const EmeaFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_BINDER.LEVY", 0.95);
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

}  // namespace qnm::pricing
