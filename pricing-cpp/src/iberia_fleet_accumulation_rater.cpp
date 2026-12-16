// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetAccumulationRater::IberiaFleetAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet accumulation");
    }
}

double IberiaFleetAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetAccumulationRater::baseRate(const IberiaFleetAccumulationInput& in) const {
    const double rate = lookup("IBERIA_FLEET_ACCUMULATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaFleetAccumulationRater::validate(const IberiaFleetAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double IberiaFleetAccumulationRater::rateLoadingForTerm(const IberiaFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ACCUMULATION.LOADINGFORTERM", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAccumulationRater::rateSurchargeByRoute(const IberiaFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ACCUMULATION.SURCHARGEBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAccumulationRater::rateCommissionForTerm(const IberiaFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ACCUMULATION.COMMISSIONFORTERM", 0.95);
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

double IberiaFleetAccumulationRater::rateReserve(const IberiaFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ACCUMULATION.RESERVE", 0.95);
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

double IberiaFleetAccumulationRater::rateReserveByClass(const IberiaFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ACCUMULATION.RESERVEBYCLASS", 0.95);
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

double IberiaFleetAccumulationRater::rateExcessByAge(const IberiaFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ACCUMULATION.EXCESSBYAGE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAccumulationRater::rateLoading(const IberiaFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ACCUMULATION.LOADING", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAccumulationRater::rateExcessForPeril(const IberiaFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ACCUMULATION.EXCESSFORPERIL", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAccumulationRater::rateExcessByClass(const IberiaFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ACCUMULATION.EXCESSBYCLASS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAccumulationRater::rateLoadingForPeril(const IberiaFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ACCUMULATION.LOADINGFORPERIL", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
