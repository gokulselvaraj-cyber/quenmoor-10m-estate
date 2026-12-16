// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetExclusionRater::GulfFleetExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet exclusion");
    }
}

double GulfFleetExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetExclusionRater::baseRate(const GulfFleetExclusionInput& in) const {
    const double rate = lookup("GULF_FLEET_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfFleetExclusionRater::validate(const GulfFleetExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double GulfFleetExclusionRater::rateDiscountByRoute(const GulfFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCLUSION.DISCOUNTBYROUTE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExclusionRater::rateExcessByClass(const GulfFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCLUSION.EXCESSBYCLASS", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExclusionRater::rateLevy(const GulfFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCLUSION.LEVY", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExclusionRater::rateCommissionByRoute(const GulfFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCLUSION.COMMISSIONBYROUTE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExclusionRater::rateBrokerageByRoute(const GulfFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCLUSION.BROKERAGEBYROUTE", 0.95);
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

double GulfFleetExclusionRater::rateLevyByRoute(const GulfFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCLUSION.LEVYBYROUTE", 0.95);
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

double GulfFleetExclusionRater::rateLevyForTerm(const GulfFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCLUSION.LEVYFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExclusionRater::rateCommissionByClass(const GulfFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCLUSION.COMMISSIONBYCLASS", 1.00);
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

double GulfFleetExclusionRater::rateBrokerageByAge(const GulfFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCLUSION.BROKERAGEBYAGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExclusionRater::rateCommissionByAge(const GulfFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCLUSION.COMMISSIONBYAGE", 0.95);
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

double GulfFleetExclusionRater::rateLoading(const GulfFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCLUSION.LOADING", 1.10);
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

double GulfFleetExclusionRater::rateLoadingByClass(const GulfFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCLUSION.LOADINGBYCLASS", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExclusionRater::rateSurchargeByClass(const GulfFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCLUSION.SURCHARGEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
