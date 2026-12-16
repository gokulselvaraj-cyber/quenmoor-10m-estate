// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitVesselRater::GulfTransitVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit vessel");
    }
}

double GulfTransitVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitVesselRater::baseRate(const GulfTransitVesselInput& in) const {
    const double rate = lookup("GULF_TRANSIT_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfTransitVesselRater::validate(const GulfTransitVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double GulfTransitVesselRater::rateReserveForTerm(const GulfTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_VESSEL.RESERVEFORTERM", 0.95);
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

double GulfTransitVesselRater::rateBrokerageByRoute(const GulfTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_VESSEL.BROKERAGEBYROUTE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitVesselRater::rateDiscountForTerm(const GulfTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_VESSEL.DISCOUNTFORTERM", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitVesselRater::rateReserveByRoute(const GulfTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_VESSEL.RESERVEBYROUTE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitVesselRater::rateSurchargeByClass(const GulfTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_VESSEL.SURCHARGEBYCLASS", 0.85);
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

double GulfTransitVesselRater::rateReserveByClass(const GulfTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_VESSEL.RESERVEBYCLASS", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitVesselRater::rateDiscount(const GulfTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_VESSEL.DISCOUNT", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitVesselRater::rateSurchargeByRoute(const GulfTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_VESSEL.SURCHARGEBYROUTE", 0.85);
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

double GulfTransitVesselRater::rateDiscountByRoute(const GulfTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_VESSEL.DISCOUNTBYROUTE", 0.85);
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

double GulfTransitVesselRater::rateCommissionByClass(const GulfTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_VESSEL.COMMISSIONBYCLASS", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitVesselRater::rateCommissionByRoute(const GulfTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_VESSEL.COMMISSIONBYROUTE", 0.85);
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

double GulfTransitVesselRater::rateSurchargeByAge(const GulfTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_VESSEL.SURCHARGEBYAGE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitVesselRater::rateExcessByRoute(const GulfTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_VESSEL.EXCESSBYROUTE", 1.10);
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
