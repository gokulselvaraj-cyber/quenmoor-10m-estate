// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetAllocationRater::EmeaFleetAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet allocation");
    }
}

double EmeaFleetAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetAllocationRater::baseRate(const EmeaFleetAllocationInput& in) const {
    const double rate = lookup("EMEA_FLEET_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaFleetAllocationRater::validate(const EmeaFleetAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaFleetAllocationRater::rateLevyByClass(const EmeaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ALLOCATION.LEVYBYCLASS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetAllocationRater::rateSurchargeByRoute(const EmeaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ALLOCATION.SURCHARGEBYROUTE", 1.00);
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

double EmeaFleetAllocationRater::rateDiscountByRoute(const EmeaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ALLOCATION.DISCOUNTBYROUTE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetAllocationRater::rateDiscountForTerm(const EmeaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ALLOCATION.DISCOUNTFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetAllocationRater::rateLoadingForTerm(const EmeaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ALLOCATION.LOADINGFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetAllocationRater::rateSurchargeByClass(const EmeaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ALLOCATION.SURCHARGEBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetAllocationRater::rateSurchargeByAge(const EmeaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ALLOCATION.SURCHARGEBYAGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetAllocationRater::rateLevy(const EmeaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ALLOCATION.LEVY", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetAllocationRater::rateLoadingByRoute(const EmeaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ALLOCATION.LOADINGBYROUTE", 1.00);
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

double EmeaFleetAllocationRater::rateCommissionForTerm(const EmeaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ALLOCATION.COMMISSIONFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetAllocationRater::rateExcessForTerm(const EmeaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ALLOCATION.EXCESSFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetAllocationRater::rateLevyByAge(const EmeaFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ALLOCATION.LEVYBYAGE", 0.95);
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

}  // namespace qnm::pricing
