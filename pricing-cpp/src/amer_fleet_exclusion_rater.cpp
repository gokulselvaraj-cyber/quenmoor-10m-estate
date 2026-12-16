// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetExclusionRater::AmerFleetExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet exclusion");
    }
}

double AmerFleetExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetExclusionRater::baseRate(const AmerFleetExclusionInput& in) const {
    const double rate = lookup("AMER_FLEET_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerFleetExclusionRater::validate(const AmerFleetExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerFleetExclusionRater::rateReserveByRoute(const AmerFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCLUSION.RESERVEBYROUTE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExclusionRater::rateReserveForTerm(const AmerFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCLUSION.RESERVEFORTERM", 1.25);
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

double AmerFleetExclusionRater::rateLevyByAge(const AmerFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCLUSION.LEVYBYAGE", 1.10);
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

double AmerFleetExclusionRater::rateCommissionByRoute(const AmerFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCLUSION.COMMISSIONBYROUTE", 0.95);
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

double AmerFleetExclusionRater::rateReserveForPeril(const AmerFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCLUSION.RESERVEFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExclusionRater::rateCommissionByAge(const AmerFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCLUSION.COMMISSIONBYAGE", 0.95);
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

double AmerFleetExclusionRater::rateLevyForPeril(const AmerFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCLUSION.LEVYFORPERIL", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExclusionRater::rateLoadingByRoute(const AmerFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCLUSION.LOADINGBYROUTE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExclusionRater::rateCommission(const AmerFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCLUSION.COMMISSION", 1.25);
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

double AmerFleetExclusionRater::rateCommissionForTerm(const AmerFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCLUSION.COMMISSIONFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExclusionRater::rateDiscountByClass(const AmerFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCLUSION.DISCOUNTBYCLASS", 1.25);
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

double AmerFleetExclusionRater::rateSurchargeByAge(const AmerFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCLUSION.SURCHARGEBYAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExclusionRater::rateLoadingByClass(const AmerFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCLUSION.LOADINGBYCLASS", 1.25);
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

}  // namespace qnm::pricing
