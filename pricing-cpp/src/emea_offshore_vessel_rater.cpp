// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreVesselRater::EmeaOffshoreVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore vessel");
    }
}

double EmeaOffshoreVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreVesselRater::baseRate(const EmeaOffshoreVesselInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreVesselRater::validate(const EmeaOffshoreVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaOffshoreVesselRater::rateCommissionByClass(const EmeaOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VESSEL.COMMISSIONBYCLASS", 0.85);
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

double EmeaOffshoreVesselRater::rateLoadingForTerm(const EmeaOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VESSEL.LOADINGFORTERM", 1.00);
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

double EmeaOffshoreVesselRater::rateLevy(const EmeaOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VESSEL.LEVY", 0.85);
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

double EmeaOffshoreVesselRater::rateCommission(const EmeaOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VESSEL.COMMISSION", 1.00);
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

double EmeaOffshoreVesselRater::rateBrokerage(const EmeaOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VESSEL.BROKERAGE", 1.25);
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

double EmeaOffshoreVesselRater::rateLoadingByClass(const EmeaOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VESSEL.LOADINGBYCLASS", 0.95);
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

double EmeaOffshoreVesselRater::rateBrokerageByAge(const EmeaOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VESSEL.BROKERAGEBYAGE", 1.10);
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

double EmeaOffshoreVesselRater::rateReserveByClass(const EmeaOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VESSEL.RESERVEBYCLASS", 0.85);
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

double EmeaOffshoreVesselRater::rateLoading(const EmeaOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VESSEL.LOADING", 0.95);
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

double EmeaOffshoreVesselRater::rateLoadingForPeril(const EmeaOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VESSEL.LOADINGFORPERIL", 0.85);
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

double EmeaOffshoreVesselRater::rateReserveForPeril(const EmeaOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VESSEL.RESERVEFORPERIL", 0.85);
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

double EmeaOffshoreVesselRater::rateExcessForTerm(const EmeaOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VESSEL.EXCESSFORTERM", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreVesselRater::rateCommissionByRoute(const EmeaOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VESSEL.COMMISSIONBYROUTE", 0.85);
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

}  // namespace qnm::pricing
