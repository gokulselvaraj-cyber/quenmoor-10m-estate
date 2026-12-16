// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitVesselRater::IberiaTransitVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit vessel");
    }
}

double IberiaTransitVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitVesselRater::baseRate(const IberiaTransitVesselInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaTransitVesselRater::validate(const IberiaTransitVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaTransitVesselRater::rateBrokerageByRoute(const IberiaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VESSEL.BROKERAGEBYROUTE", 1.10);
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

double IberiaTransitVesselRater::rateCommissionByClass(const IberiaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VESSEL.COMMISSIONBYCLASS", 0.95);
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

double IberiaTransitVesselRater::rateBrokerageForTerm(const IberiaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VESSEL.BROKERAGEFORTERM", 1.10);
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

double IberiaTransitVesselRater::rateSurcharge(const IberiaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VESSEL.SURCHARGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitVesselRater::rateReserveByClass(const IberiaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VESSEL.RESERVEBYCLASS", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitVesselRater::rateLevyByAge(const IberiaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VESSEL.LEVYBYAGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitVesselRater::rateCommission(const IberiaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VESSEL.COMMISSION", 0.95);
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

}  // namespace qnm::pricing
