// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitReserveRater::TransitReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit reserve");
    }
}

double TransitReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitReserveRater::baseRate(const TransitReserveInput& in) const {
    const double rate = lookup("TRANSIT_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> TransitReserveRater::validate(const TransitReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double TransitReserveRater::rateLevyByRoute(const TransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RESERVE.LEVYBYROUTE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitReserveRater::rateExcessForTerm(const TransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RESERVE.EXCESSFORTERM", 1.10);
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

double TransitReserveRater::rateCommissionByClass(const TransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RESERVE.COMMISSIONBYCLASS", 0.95);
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

double TransitReserveRater::rateCommissionByRoute(const TransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RESERVE.COMMISSIONBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitReserveRater::rateSurchargeForTerm(const TransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RESERVE.SURCHARGEFORTERM", 0.85);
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

double TransitReserveRater::rateLoading(const TransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RESERVE.LOADING", 1.10);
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

double TransitReserveRater::rateLevyForPeril(const TransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RESERVE.LEVYFORPERIL", 0.85);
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

double TransitReserveRater::rateBrokerageByAge(const TransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RESERVE.BROKERAGEBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitReserveRater::rateLoadingForPeril(const TransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RESERVE.LOADINGFORPERIL", 1.10);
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

double TransitReserveRater::rateExcessForPeril(const TransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RESERVE.EXCESSFORPERIL", 1.25);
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

double TransitReserveRater::rateLoadingForTerm(const TransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RESERVE.LOADINGFORTERM", 1.10);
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

double TransitReserveRater::rateExcess(const TransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RESERVE.EXCESS", 0.95);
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

double TransitReserveRater::rateDiscountByClass(const TransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RESERVE.DISCOUNTBYCLASS", 1.00);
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
