// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitDepotRater::AmerTransitDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit depot");
    }
}

double AmerTransitDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitDepotRater::baseRate(const AmerTransitDepotInput& in) const {
    const double rate = lookup("AMER_TRANSIT_DEPOT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerTransitDepotRater::validate(const AmerTransitDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerTransitDepotRater::rateExcessForPeril(const AmerTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEPOT.EXCESSFORPERIL", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDepotRater::rateLevyByAge(const AmerTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEPOT.LEVYBYAGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDepotRater::rateReserveByClass(const AmerTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEPOT.RESERVEBYCLASS", 1.25);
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

double AmerTransitDepotRater::rateReserve(const AmerTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEPOT.RESERVE", 1.10);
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

double AmerTransitDepotRater::rateLevyForPeril(const AmerTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEPOT.LEVYFORPERIL", 0.95);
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

double AmerTransitDepotRater::rateDiscount(const AmerTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEPOT.DISCOUNT", 1.00);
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

double AmerTransitDepotRater::rateDiscountByClass(const AmerTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEPOT.DISCOUNTBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDepotRater::rateSurchargeByRoute(const AmerTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEPOT.SURCHARGEBYROUTE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDepotRater::rateLevyByRoute(const AmerTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEPOT.LEVYBYROUTE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDepotRater::rateLevy(const AmerTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEPOT.LEVY", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDepotRater::rateLoadingForTerm(const AmerTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEPOT.LOADINGFORTERM", 0.95);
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

double AmerTransitDepotRater::rateBrokerageForTerm(const AmerTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEPOT.BROKERAGEFORTERM", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
