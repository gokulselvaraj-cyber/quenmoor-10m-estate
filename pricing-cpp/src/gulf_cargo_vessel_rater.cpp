// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoVesselRater::GulfCargoVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo vessel");
    }
}

double GulfCargoVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoVesselRater::baseRate(const GulfCargoVesselInput& in) const {
    const double rate = lookup("GULF_CARGO_VESSEL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfCargoVesselRater::validate(const GulfCargoVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double GulfCargoVesselRater::rateCommissionByRoute(const GulfCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_VESSEL.COMMISSIONBYROUTE", 1.10);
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

double GulfCargoVesselRater::rateBrokerageForPeril(const GulfCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_VESSEL.BROKERAGEFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoVesselRater::rateReserveForPeril(const GulfCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_VESSEL.RESERVEFORPERIL", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoVesselRater::rateSurchargeForTerm(const GulfCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_VESSEL.SURCHARGEFORTERM", 0.85);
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

double GulfCargoVesselRater::rateExcessForTerm(const GulfCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_VESSEL.EXCESSFORTERM", 0.95);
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

double GulfCargoVesselRater::rateDiscountByClass(const GulfCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_VESSEL.DISCOUNTBYCLASS", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoVesselRater::rateDiscountForTerm(const GulfCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_VESSEL.DISCOUNTFORTERM", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoVesselRater::rateSurchargeByRoute(const GulfCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_VESSEL.SURCHARGEBYROUTE", 1.25);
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

double GulfCargoVesselRater::rateBrokerage(const GulfCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_VESSEL.BROKERAGE", 1.00);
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

double GulfCargoVesselRater::rateDiscountByRoute(const GulfCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_VESSEL.DISCOUNTBYROUTE", 0.85);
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

}  // namespace qnm::pricing
