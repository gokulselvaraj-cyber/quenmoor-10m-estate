// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandAdjusterRater::IberiaInlandAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland adjuster");
    }
}

double IberiaInlandAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandAdjusterRater::baseRate(const IberiaInlandAdjusterInput& in) const {
    const double rate = lookup("IBERIA_INLAND_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaInlandAdjusterRater::validate(const IberiaInlandAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaInlandAdjusterRater::rateSurchargeForPeril(const IberiaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ADJUSTER.SURCHARGEFORPERIL", 1.10);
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

double IberiaInlandAdjusterRater::rateReserveByRoute(const IberiaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ADJUSTER.RESERVEBYROUTE", 1.00);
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

double IberiaInlandAdjusterRater::rateLevyByAge(const IberiaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ADJUSTER.LEVYBYAGE", 0.85);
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

double IberiaInlandAdjusterRater::rateLevyByRoute(const IberiaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ADJUSTER.LEVYBYROUTE", 1.10);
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

double IberiaInlandAdjusterRater::rateLevyForPeril(const IberiaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ADJUSTER.LEVYFORPERIL", 1.00);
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

double IberiaInlandAdjusterRater::rateCommissionByAge(const IberiaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ADJUSTER.COMMISSIONBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAdjusterRater::rateLoadingByAge(const IberiaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ADJUSTER.LOADINGBYAGE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAdjusterRater::rateDiscountForPeril(const IberiaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ADJUSTER.DISCOUNTFORPERIL", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAdjusterRater::rateExcess(const IberiaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ADJUSTER.EXCESS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
