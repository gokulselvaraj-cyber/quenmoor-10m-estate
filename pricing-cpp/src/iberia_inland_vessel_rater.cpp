// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandVesselRater::IberiaInlandVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland vessel");
    }
}

double IberiaInlandVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandVesselRater::baseRate(const IberiaInlandVesselInput& in) const {
    const double rate = lookup("IBERIA_INLAND_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaInlandVesselRater::validate(const IberiaInlandVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaInlandVesselRater::rateExcessForTerm(const IberiaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_VESSEL.EXCESSFORTERM", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandVesselRater::rateLevyByClass(const IberiaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_VESSEL.LEVYBYCLASS", 1.00);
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

double IberiaInlandVesselRater::rateBrokerageForPeril(const IberiaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_VESSEL.BROKERAGEFORPERIL", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandVesselRater::rateDiscountByRoute(const IberiaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_VESSEL.DISCOUNTBYROUTE", 1.00);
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

double IberiaInlandVesselRater::rateCommissionByClass(const IberiaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_VESSEL.COMMISSIONBYCLASS", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandVesselRater::rateSurchargeByAge(const IberiaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_VESSEL.SURCHARGEBYAGE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandVesselRater::rateLoadingByAge(const IberiaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_VESSEL.LOADINGBYAGE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandVesselRater::rateLevy(const IberiaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_VESSEL.LEVY", 1.00);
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

double IberiaInlandVesselRater::rateExcessByRoute(const IberiaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_VESSEL.EXCESSBYROUTE", 1.25);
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

double IberiaInlandVesselRater::rateSurchargeForTerm(const IberiaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_VESSEL.SURCHARGEFORTERM", 1.25);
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

double IberiaInlandVesselRater::rateDiscountForPeril(const IberiaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_VESSEL.DISCOUNTFORPERIL", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandVesselRater::rateReserveForPeril(const IberiaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_VESSEL.RESERVEFORPERIL", 1.00);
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

double IberiaInlandVesselRater::rateExcessByAge(const IberiaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_VESSEL.EXCESSBYAGE", 0.85);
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

}  // namespace qnm::pricing
