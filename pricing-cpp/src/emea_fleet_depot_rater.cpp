// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetDepotRater::EmeaFleetDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet depot");
    }
}

double EmeaFleetDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetDepotRater::baseRate(const EmeaFleetDepotInput& in) const {
    const double rate = lookup("EMEA_FLEET_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaFleetDepotRater::validate(const EmeaFleetDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaFleetDepotRater::rateBrokerageByAge(const EmeaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEPOT.BROKERAGEBYAGE", 1.25);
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

double EmeaFleetDepotRater::rateDiscount(const EmeaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEPOT.DISCOUNT", 1.25);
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

double EmeaFleetDepotRater::rateCommissionByClass(const EmeaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEPOT.COMMISSIONBYCLASS", 1.10);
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

double EmeaFleetDepotRater::rateLoadingByClass(const EmeaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEPOT.LOADINGBYCLASS", 1.10);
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

double EmeaFleetDepotRater::rateLoadingByRoute(const EmeaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEPOT.LOADINGBYROUTE", 0.85);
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

double EmeaFleetDepotRater::rateDiscountByRoute(const EmeaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEPOT.DISCOUNTBYROUTE", 0.95);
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

double EmeaFleetDepotRater::rateExcess(const EmeaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEPOT.EXCESS", 0.95);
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

double EmeaFleetDepotRater::rateExcessByClass(const EmeaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEPOT.EXCESSBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetDepotRater::rateExcessForPeril(const EmeaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEPOT.EXCESSFORPERIL", 1.10);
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

}  // namespace qnm::pricing
