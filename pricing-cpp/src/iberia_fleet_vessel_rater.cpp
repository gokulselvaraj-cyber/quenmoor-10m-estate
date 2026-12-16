// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetVesselRater::IberiaFleetVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet vessel");
    }
}

double IberiaFleetVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetVesselRater::baseRate(const IberiaFleetVesselInput& in) const {
    const double rate = lookup("IBERIA_FLEET_VESSEL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaFleetVesselRater::validate(const IberiaFleetVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaFleetVesselRater::rateCommissionForPeril(const IberiaFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VESSEL.COMMISSIONFORPERIL", 0.95);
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

double IberiaFleetVesselRater::rateSurchargeForPeril(const IberiaFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VESSEL.SURCHARGEFORPERIL", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetVesselRater::rateSurchargeByClass(const IberiaFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VESSEL.SURCHARGEBYCLASS", 0.95);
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

double IberiaFleetVesselRater::rateSurcharge(const IberiaFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VESSEL.SURCHARGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetVesselRater::rateLoadingForPeril(const IberiaFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VESSEL.LOADINGFORPERIL", 1.00);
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

double IberiaFleetVesselRater::rateLevyForTerm(const IberiaFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VESSEL.LEVYFORTERM", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetVesselRater::rateExcessForTerm(const IberiaFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VESSEL.EXCESSFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetVesselRater::rateExcessByRoute(const IberiaFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VESSEL.EXCESSBYROUTE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetVesselRater::rateLevyForPeril(const IberiaFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VESSEL.LEVYFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetVesselRater::rateReserveForTerm(const IberiaFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VESSEL.RESERVEFORTERM", 0.85);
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

double IberiaFleetVesselRater::rateLevyByAge(const IberiaFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VESSEL.LEVYBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
