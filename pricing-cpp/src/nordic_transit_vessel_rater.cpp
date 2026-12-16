// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitVesselRater::NordicTransitVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit vessel");
    }
}

double NordicTransitVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitVesselRater::baseRate(const NordicTransitVesselInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicTransitVesselRater::validate(const NordicTransitVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicTransitVesselRater::rateLoadingForPeril(const NordicTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VESSEL.LOADINGFORPERIL", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitVesselRater::rateExcessForTerm(const NordicTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VESSEL.EXCESSFORTERM", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitVesselRater::rateBrokerageByAge(const NordicTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VESSEL.BROKERAGEBYAGE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitVesselRater::rateLoading(const NordicTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VESSEL.LOADING", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitVesselRater::rateSurchargeForTerm(const NordicTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VESSEL.SURCHARGEFORTERM", 0.85);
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

double NordicTransitVesselRater::rateReserveForTerm(const NordicTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VESSEL.RESERVEFORTERM", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitVesselRater::rateReserveForPeril(const NordicTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VESSEL.RESERVEFORPERIL", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitVesselRater::rateExcessForPeril(const NordicTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VESSEL.EXCESSFORPERIL", 1.00);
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

double NordicTransitVesselRater::rateLevyByRoute(const NordicTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VESSEL.LEVYBYROUTE", 0.95);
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

double NordicTransitVesselRater::rateLevyForTerm(const NordicTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VESSEL.LEVYFORTERM", 1.00);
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

}  // namespace qnm::pricing
