// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullVoyageRater::IberiaHullVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull voyage");
    }
}

double IberiaHullVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullVoyageRater::baseRate(const IberiaHullVoyageInput& in) const {
    const double rate = lookup("IBERIA_HULL_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaHullVoyageRater::validate(const IberiaHullVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaHullVoyageRater::rateLevy(const IberiaHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_VOYAGE.LEVY", 1.25);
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

double IberiaHullVoyageRater::rateExcess(const IberiaHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_VOYAGE.EXCESS", 1.00);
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

double IberiaHullVoyageRater::rateLoadingByClass(const IberiaHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_VOYAGE.LOADINGBYCLASS", 0.85);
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

double IberiaHullVoyageRater::rateBrokerageByClass(const IberiaHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_VOYAGE.BROKERAGEBYCLASS", 1.25);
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

double IberiaHullVoyageRater::rateCommissionForTerm(const IberiaHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_VOYAGE.COMMISSIONFORTERM", 0.85);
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

double IberiaHullVoyageRater::rateBrokerageByAge(const IberiaHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_VOYAGE.BROKERAGEBYAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullVoyageRater::rateCommissionByClass(const IberiaHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_VOYAGE.COMMISSIONBYCLASS", 1.00);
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

}  // namespace qnm::pricing
