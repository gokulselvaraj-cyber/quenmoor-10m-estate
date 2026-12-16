// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetClaimRater::FleetClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet claim");
    }
}

double FleetClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetClaimRater::baseRate(const FleetClaimInput& in) const {
    const double rate = lookup("FLEET_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> FleetClaimRater::validate(const FleetClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double FleetClaimRater::rateCommissionByRoute(const FleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAIM.COMMISSIONBYROUTE", 1.00);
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

double FleetClaimRater::rateExcessForPeril(const FleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAIM.EXCESSFORPERIL", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetClaimRater::rateBrokerageForTerm(const FleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAIM.BROKERAGEFORTERM", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetClaimRater::rateDiscountForTerm(const FleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAIM.DISCOUNTFORTERM", 1.10);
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

double FleetClaimRater::rateCommissionByAge(const FleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAIM.COMMISSIONBYAGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetClaimRater::rateReserve(const FleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAIM.RESERVE", 1.00);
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

double FleetClaimRater::rateCommissionForTerm(const FleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAIM.COMMISSIONFORTERM", 1.00);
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

double FleetClaimRater::rateCommissionForPeril(const FleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAIM.COMMISSIONFORPERIL", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetClaimRater::rateExcessForTerm(const FleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAIM.EXCESSFORTERM", 1.25);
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

double FleetClaimRater::rateReserveByClass(const FleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAIM.RESERVEBYCLASS", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetClaimRater::rateDiscountByRoute(const FleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAIM.DISCOUNTBYROUTE", 0.95);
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

double FleetClaimRater::rateDiscount(const FleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAIM.DISCOUNT", 1.00);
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

}  // namespace qnm::pricing
