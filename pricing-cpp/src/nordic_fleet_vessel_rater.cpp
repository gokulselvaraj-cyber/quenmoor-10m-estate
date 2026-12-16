// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetVesselRater::NordicFleetVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet vessel");
    }
}

double NordicFleetVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetVesselRater::baseRate(const NordicFleetVesselInput& in) const {
    const double rate = lookup("NORDIC_FLEET_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicFleetVesselRater::validate(const NordicFleetVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double NordicFleetVesselRater::rateReserveForTerm(const NordicFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VESSEL.RESERVEFORTERM", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetVesselRater::rateExcessByClass(const NordicFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VESSEL.EXCESSBYCLASS", 0.95);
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

double NordicFleetVesselRater::rateExcessForTerm(const NordicFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VESSEL.EXCESSFORTERM", 1.10);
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

double NordicFleetVesselRater::rateLevyForPeril(const NordicFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VESSEL.LEVYFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetVesselRater::rateDiscount(const NordicFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VESSEL.DISCOUNT", 1.00);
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

double NordicFleetVesselRater::rateDiscountByAge(const NordicFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VESSEL.DISCOUNTBYAGE", 1.00);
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

double NordicFleetVesselRater::rateBrokerage(const NordicFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VESSEL.BROKERAGE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetVesselRater::rateExcessByRoute(const NordicFleetVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VESSEL.EXCESSBYROUTE", 0.95);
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

}  // namespace qnm::pricing
