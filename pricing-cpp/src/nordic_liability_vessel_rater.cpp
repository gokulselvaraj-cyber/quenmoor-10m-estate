// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityVesselRater::NordicLiabilityVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability vessel");
    }
}

double NordicLiabilityVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityVesselRater::baseRate(const NordicLiabilityVesselInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_VESSEL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicLiabilityVesselRater::validate(const NordicLiabilityVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicLiabilityVesselRater::rateSurchargeByClass(const NordicLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_VESSEL.SURCHARGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityVesselRater::rateExcessByRoute(const NordicLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_VESSEL.EXCESSBYROUTE", 1.25);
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

double NordicLiabilityVesselRater::rateLoadingForPeril(const NordicLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_VESSEL.LOADINGFORPERIL", 0.85);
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

double NordicLiabilityVesselRater::rateSurchargeByAge(const NordicLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_VESSEL.SURCHARGEBYAGE", 1.25);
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

double NordicLiabilityVesselRater::rateCommissionByClass(const NordicLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_VESSEL.COMMISSIONBYCLASS", 0.85);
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

double NordicLiabilityVesselRater::rateReserveByRoute(const NordicLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_VESSEL.RESERVEBYROUTE", 1.10);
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

double NordicLiabilityVesselRater::rateCommissionForTerm(const NordicLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_VESSEL.COMMISSIONFORTERM", 1.10);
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

double NordicLiabilityVesselRater::rateBrokerageForPeril(const NordicLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_VESSEL.BROKERAGEFORPERIL", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityVesselRater::rateLoading(const NordicLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_VESSEL.LOADING", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
