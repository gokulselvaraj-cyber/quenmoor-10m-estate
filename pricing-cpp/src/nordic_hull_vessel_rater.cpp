// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullVesselRater::NordicHullVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull vessel");
    }
}

double NordicHullVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullVesselRater::baseRate(const NordicHullVesselInput& in) const {
    const double rate = lookup("NORDIC_HULL_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicHullVesselRater::validate(const NordicHullVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicHullVesselRater::rateSurchargeByClass(const NordicHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_VESSEL.SURCHARGEBYCLASS", 0.95);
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

double NordicHullVesselRater::rateExcessByAge(const NordicHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_VESSEL.EXCESSBYAGE", 1.10);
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

double NordicHullVesselRater::rateBrokerageForTerm(const NordicHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_VESSEL.BROKERAGEFORTERM", 1.10);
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

double NordicHullVesselRater::rateExcessByClass(const NordicHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_VESSEL.EXCESSBYCLASS", 0.85);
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

double NordicHullVesselRater::rateSurchargeByRoute(const NordicHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_VESSEL.SURCHARGEBYROUTE", 1.25);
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

double NordicHullVesselRater::rateSurchargeForTerm(const NordicHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_VESSEL.SURCHARGEFORTERM", 1.25);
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

double NordicHullVesselRater::rateBrokerage(const NordicHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_VESSEL.BROKERAGE", 1.10);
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

double NordicHullVesselRater::rateBrokerageByRoute(const NordicHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_VESSEL.BROKERAGEBYROUTE", 0.95);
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

double NordicHullVesselRater::rateLevyByClass(const NordicHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_VESSEL.LEVYBYCLASS", 0.95);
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

}  // namespace qnm::pricing
