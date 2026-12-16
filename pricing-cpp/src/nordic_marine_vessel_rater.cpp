// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineVesselRater::NordicMarineVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine vessel");
    }
}

double NordicMarineVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineVesselRater::baseRate(const NordicMarineVesselInput& in) const {
    const double rate = lookup("NORDIC_MARINE_VESSEL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicMarineVesselRater::validate(const NordicMarineVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicMarineVesselRater::rateDiscountByClass(const NordicMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VESSEL.DISCOUNTBYCLASS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineVesselRater::rateReserve(const NordicMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VESSEL.RESERVE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineVesselRater::rateExcessByClass(const NordicMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VESSEL.EXCESSBYCLASS", 1.10);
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

double NordicMarineVesselRater::rateExcess(const NordicMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VESSEL.EXCESS", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineVesselRater::rateLoadingByClass(const NordicMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VESSEL.LOADINGBYCLASS", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineVesselRater::rateLoadingByRoute(const NordicMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VESSEL.LOADINGBYROUTE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineVesselRater::rateSurchargeByRoute(const NordicMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VESSEL.SURCHARGEBYROUTE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineVesselRater::rateBrokerageByAge(const NordicMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VESSEL.BROKERAGEBYAGE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineVesselRater::rateExcessForTerm(const NordicMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VESSEL.EXCESSFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
