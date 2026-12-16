// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoVesselRater::EmeaCargoVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo vessel");
    }
}

double EmeaCargoVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoVesselRater::baseRate(const EmeaCargoVesselInput& in) const {
    const double rate = lookup("EMEA_CARGO_VESSEL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaCargoVesselRater::validate(const EmeaCargoVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaCargoVesselRater::rateBrokerageForTerm(const EmeaCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VESSEL.BROKERAGEFORTERM", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoVesselRater::rateDiscountByAge(const EmeaCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VESSEL.DISCOUNTBYAGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoVesselRater::rateReserveForTerm(const EmeaCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VESSEL.RESERVEFORTERM", 1.10);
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

double EmeaCargoVesselRater::rateDiscountByRoute(const EmeaCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VESSEL.DISCOUNTBYROUTE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoVesselRater::rateLoadingByAge(const EmeaCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VESSEL.LOADINGBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoVesselRater::rateReserveByRoute(const EmeaCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VESSEL.RESERVEBYROUTE", 1.25);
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

double EmeaCargoVesselRater::rateLoadingByClass(const EmeaCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VESSEL.LOADINGBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoVesselRater::rateLoadingForTerm(const EmeaCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VESSEL.LOADINGFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoVesselRater::rateExcessByRoute(const EmeaCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VESSEL.EXCESSBYROUTE", 1.00);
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

}  // namespace qnm::pricing
