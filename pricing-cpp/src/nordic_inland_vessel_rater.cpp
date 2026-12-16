// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandVesselRater::NordicInlandVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland vessel");
    }
}

double NordicInlandVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandVesselRater::baseRate(const NordicInlandVesselInput& in) const {
    const double rate = lookup("NORDIC_INLAND_VESSEL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicInlandVesselRater::validate(const NordicInlandVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicInlandVesselRater::rateDiscountByClass(const NordicInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VESSEL.DISCOUNTBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandVesselRater::rateLevyByClass(const NordicInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VESSEL.LEVYBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandVesselRater::rateReserveByClass(const NordicInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VESSEL.RESERVEBYCLASS", 1.25);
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

double NordicInlandVesselRater::rateBrokerageByClass(const NordicInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VESSEL.BROKERAGEBYCLASS", 0.95);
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

double NordicInlandVesselRater::rateExcessByClass(const NordicInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VESSEL.EXCESSBYCLASS", 1.10);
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

double NordicInlandVesselRater::rateReserveByRoute(const NordicInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VESSEL.RESERVEBYROUTE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandVesselRater::rateBrokerageByAge(const NordicInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VESSEL.BROKERAGEBYAGE", 1.10);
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

double NordicInlandVesselRater::rateDiscountByAge(const NordicInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VESSEL.DISCOUNTBYAGE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandVesselRater::rateBrokerageForTerm(const NordicInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VESSEL.BROKERAGEFORTERM", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandVesselRater::rateReserveForTerm(const NordicInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VESSEL.RESERVEFORTERM", 1.25);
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

double NordicInlandVesselRater::rateSurchargeByAge(const NordicInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VESSEL.SURCHARGEBYAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandVesselRater::rateExcess(const NordicInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VESSEL.EXCESS", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
