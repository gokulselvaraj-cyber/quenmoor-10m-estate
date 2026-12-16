// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitDepotRater::IberiaTransitDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit depot");
    }
}

double IberiaTransitDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitDepotRater::baseRate(const IberiaTransitDepotInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaTransitDepotRater::validate(const IberiaTransitDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaTransitDepotRater::rateLoading(const IberiaTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEPOT.LOADING", 1.00);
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

double IberiaTransitDepotRater::rateReserveForTerm(const IberiaTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEPOT.RESERVEFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitDepotRater::rateBrokerage(const IberiaTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEPOT.BROKERAGE", 1.25);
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

double IberiaTransitDepotRater::rateBrokerageForPeril(const IberiaTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEPOT.BROKERAGEFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitDepotRater::rateBrokerageForTerm(const IberiaTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEPOT.BROKERAGEFORTERM", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitDepotRater::rateCommissionForTerm(const IberiaTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEPOT.COMMISSIONFORTERM", 0.95);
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

double IberiaTransitDepotRater::rateCommissionByRoute(const IberiaTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEPOT.COMMISSIONBYROUTE", 0.95);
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

double IberiaTransitDepotRater::rateLevyByRoute(const IberiaTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEPOT.LEVYBYROUTE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitDepotRater::rateReserve(const IberiaTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEPOT.RESERVE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitDepotRater::rateReserveByRoute(const IberiaTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEPOT.RESERVEBYROUTE", 1.25);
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

double IberiaTransitDepotRater::rateExcessByAge(const IberiaTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEPOT.EXCESSBYAGE", 0.85);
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

double IberiaTransitDepotRater::rateSurchargeForTerm(const IberiaTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEPOT.SURCHARGEFORTERM", 1.10);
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

double IberiaTransitDepotRater::rateLoadingForTerm(const IberiaTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEPOT.LOADINGFORTERM", 0.95);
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

}  // namespace qnm::pricing
