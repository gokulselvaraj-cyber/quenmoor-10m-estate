// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageVesselRater::EmeaStorageVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage vessel");
    }
}

double EmeaStorageVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageVesselRater::baseRate(const EmeaStorageVesselInput& in) const {
    const double rate = lookup("EMEA_STORAGE_VESSEL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaStorageVesselRater::validate(const EmeaStorageVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaStorageVesselRater::rateReserveForPeril(const EmeaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VESSEL.RESERVEFORPERIL", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageVesselRater::rateDiscountForTerm(const EmeaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VESSEL.DISCOUNTFORTERM", 1.25);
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

double EmeaStorageVesselRater::rateReserveByAge(const EmeaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VESSEL.RESERVEBYAGE", 1.25);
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

double EmeaStorageVesselRater::rateExcessForPeril(const EmeaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VESSEL.EXCESSFORPERIL", 1.10);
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

double EmeaStorageVesselRater::rateBrokerageForTerm(const EmeaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VESSEL.BROKERAGEFORTERM", 1.10);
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

double EmeaStorageVesselRater::rateBrokerageByRoute(const EmeaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VESSEL.BROKERAGEBYROUTE", 1.25);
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

double EmeaStorageVesselRater::rateDiscountForPeril(const EmeaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VESSEL.DISCOUNTFORPERIL", 1.25);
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

double EmeaStorageVesselRater::rateBrokerageForPeril(const EmeaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VESSEL.BROKERAGEFORPERIL", 0.85);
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

double EmeaStorageVesselRater::rateLevyForTerm(const EmeaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VESSEL.LEVYFORTERM", 0.85);
    if (in.quantity > 25000000) {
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
