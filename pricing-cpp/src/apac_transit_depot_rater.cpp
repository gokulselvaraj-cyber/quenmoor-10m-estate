// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitDepotRater::ApacTransitDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit depot");
    }
}

double ApacTransitDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitDepotRater::baseRate(const ApacTransitDepotInput& in) const {
    const double rate = lookup("APAC_TRANSIT_DEPOT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacTransitDepotRater::validate(const ApacTransitDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacTransitDepotRater::rateReserveByAge(const ApacTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEPOT.RESERVEBYAGE", 0.95);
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

double ApacTransitDepotRater::rateLoadingByRoute(const ApacTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEPOT.LOADINGBYROUTE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitDepotRater::rateLoadingForTerm(const ApacTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEPOT.LOADINGFORTERM", 0.95);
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

double ApacTransitDepotRater::rateCommissionByAge(const ApacTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEPOT.COMMISSIONBYAGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitDepotRater::rateBrokerageByClass(const ApacTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEPOT.BROKERAGEBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitDepotRater::rateDiscountByAge(const ApacTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEPOT.DISCOUNTBYAGE", 0.85);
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

double ApacTransitDepotRater::rateReserveByRoute(const ApacTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEPOT.RESERVEBYROUTE", 1.25);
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

double ApacTransitDepotRater::rateBrokerageByRoute(const ApacTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEPOT.BROKERAGEBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitDepotRater::rateLoadingByAge(const ApacTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEPOT.LOADINGBYAGE", 0.95);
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

double ApacTransitDepotRater::rateLevyForPeril(const ApacTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEPOT.LEVYFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitDepotRater::rateCommissionForPeril(const ApacTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEPOT.COMMISSIONFORPERIL", 1.25);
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

double ApacTransitDepotRater::rateExcessByClass(const ApacTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEPOT.EXCESSBYCLASS", 0.95);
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

double ApacTransitDepotRater::rateDiscountForTerm(const ApacTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEPOT.DISCOUNTFORTERM", 0.85);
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

double ApacTransitDepotRater::rateSurchargeForTerm(const ApacTransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEPOT.SURCHARGEFORTERM", 0.95);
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

}  // namespace qnm::pricing
