// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoVesselRater::CargoVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo vessel");
    }
}

double CargoVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoVesselRater::baseRate(const CargoVesselInput& in) const {
    const double rate = lookup("CARGO_VESSEL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> CargoVesselRater::validate(const CargoVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double CargoVesselRater::rateBrokerageForTerm(const CargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_VESSEL.BROKERAGEFORTERM", 1.10);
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

double CargoVesselRater::rateLoading(const CargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_VESSEL.LOADING", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoVesselRater::rateCommissionForPeril(const CargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_VESSEL.COMMISSIONFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoVesselRater::rateDiscountByRoute(const CargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_VESSEL.DISCOUNTBYROUTE", 1.00);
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

double CargoVesselRater::rateLoadingForPeril(const CargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_VESSEL.LOADINGFORPERIL", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoVesselRater::rateSurchargeByClass(const CargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_VESSEL.SURCHARGEBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoVesselRater::rateReserveByClass(const CargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_VESSEL.RESERVEBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoVesselRater::rateLevyByClass(const CargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_VESSEL.LEVYBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoVesselRater::rateLevy(const CargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_VESSEL.LEVY", 1.10);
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

double CargoVesselRater::rateReserve(const CargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_VESSEL.RESERVE", 0.85);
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

}  // namespace qnm::pricing
