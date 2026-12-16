// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetDepotRater::ApacFleetDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet depot");
    }
}

double ApacFleetDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetDepotRater::baseRate(const ApacFleetDepotInput& in) const {
    const double rate = lookup("APAC_FLEET_DEPOT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacFleetDepotRater::validate(const ApacFleetDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacFleetDepotRater::rateReserveByClass(const ApacFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEPOT.RESERVEBYCLASS", 1.25);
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

double ApacFleetDepotRater::rateLevyForTerm(const ApacFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEPOT.LEVYFORTERM", 1.25);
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

double ApacFleetDepotRater::rateDiscountForTerm(const ApacFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEPOT.DISCOUNTFORTERM", 1.10);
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

double ApacFleetDepotRater::rateLoadingByClass(const ApacFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEPOT.LOADINGBYCLASS", 0.95);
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

double ApacFleetDepotRater::rateDiscount(const ApacFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEPOT.DISCOUNT", 1.00);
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

double ApacFleetDepotRater::rateCommissionByRoute(const ApacFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEPOT.COMMISSIONBYROUTE", 1.10);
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

double ApacFleetDepotRater::rateReserveByRoute(const ApacFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEPOT.RESERVEBYROUTE", 1.25);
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

double ApacFleetDepotRater::rateCommissionByAge(const ApacFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEPOT.COMMISSIONBYAGE", 0.85);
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

double ApacFleetDepotRater::rateLevyForPeril(const ApacFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEPOT.LEVYFORPERIL", 1.10);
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

double ApacFleetDepotRater::rateLoadingByAge(const ApacFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEPOT.LOADINGBYAGE", 0.85);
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

}  // namespace qnm::pricing
