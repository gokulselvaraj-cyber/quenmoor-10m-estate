// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullSalvageRater::IberiaHullSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull salvage");
    }
}

double IberiaHullSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullSalvageRater::baseRate(const IberiaHullSalvageInput& in) const {
    const double rate = lookup("IBERIA_HULL_SALVAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaHullSalvageRater::validate(const IberiaHullSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaHullSalvageRater::rateReserveByRoute(const IberiaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SALVAGE.RESERVEBYROUTE", 1.10);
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

double IberiaHullSalvageRater::rateLevyForPeril(const IberiaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SALVAGE.LEVYFORPERIL", 1.25);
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

double IberiaHullSalvageRater::rateCommissionByClass(const IberiaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SALVAGE.COMMISSIONBYCLASS", 1.00);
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

double IberiaHullSalvageRater::rateBrokerage(const IberiaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SALVAGE.BROKERAGE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSalvageRater::rateSurchargeByAge(const IberiaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SALVAGE.SURCHARGEBYAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSalvageRater::rateReserveByClass(const IberiaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SALVAGE.RESERVEBYCLASS", 0.85);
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

double IberiaHullSalvageRater::rateDiscountByClass(const IberiaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SALVAGE.DISCOUNTBYCLASS", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSalvageRater::rateReserveByAge(const IberiaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SALVAGE.RESERVEBYAGE", 1.00);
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

double IberiaHullSalvageRater::rateExcess(const IberiaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SALVAGE.EXCESS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSalvageRater::rateLoadingByRoute(const IberiaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SALVAGE.LOADINGBYROUTE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSalvageRater::rateLoadingForTerm(const IberiaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SALVAGE.LOADINGFORTERM", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSalvageRater::rateReserveForPeril(const IberiaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SALVAGE.RESERVEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
