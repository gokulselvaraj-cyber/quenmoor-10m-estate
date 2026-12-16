// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetVesselRater::GulfFleetVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet vessel");
    }
}

double GulfFleetVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetVesselRater::baseRate(const GulfFleetVesselInput& in) const {
    const double rate = lookup("GULF_FLEET_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfFleetVesselRater::validate(const GulfFleetVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double GulfFleetVesselRater::rateLoadingByRoute(const GulfFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_VESSEL.LOADINGBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetVesselRater::rateExcessByRoute(const GulfFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_VESSEL.EXCESSBYROUTE", 1.00);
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

double GulfFleetVesselRater::rateCommission(const GulfFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_VESSEL.COMMISSION", 1.25);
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

double GulfFleetVesselRater::rateLoadingForTerm(const GulfFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_VESSEL.LOADINGFORTERM", 1.10);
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

double GulfFleetVesselRater::rateLoading(const GulfFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_VESSEL.LOADING", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetVesselRater::rateSurchargeByClass(const GulfFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_VESSEL.SURCHARGEBYCLASS", 0.85);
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

double GulfFleetVesselRater::rateLevyByAge(const GulfFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_VESSEL.LEVYBYAGE", 1.25);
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

double GulfFleetVesselRater::rateCommissionForPeril(const GulfFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_VESSEL.COMMISSIONFORPERIL", 1.25);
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

double GulfFleetVesselRater::rateLevyForPeril(const GulfFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_VESSEL.LEVYFORPERIL", 1.25);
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

double GulfFleetVesselRater::rateExcessByClass(const GulfFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_VESSEL.EXCESSBYCLASS", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetVesselRater::rateBrokerageForTerm(const GulfFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_VESSEL.BROKERAGEFORTERM", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetVesselRater::rateDiscountByAge(const GulfFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_VESSEL.DISCOUNTBYAGE", 1.00);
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

double GulfFleetVesselRater::rateBrokerageByRoute(const GulfFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_VESSEL.BROKERAGEBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetVesselRater::rateReserveByAge(const GulfFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_VESSEL.RESERVEBYAGE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
