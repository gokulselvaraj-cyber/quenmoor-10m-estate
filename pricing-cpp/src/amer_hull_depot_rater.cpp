// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullDepotRater::AmerHullDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull depot");
    }
}

double AmerHullDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullDepotRater::baseRate(const AmerHullDepotInput& in) const {
    const double rate = lookup("AMER_HULL_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerHullDepotRater::validate(const AmerHullDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerHullDepotRater::rateLevyByRoute(const AmerHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEPOT.LEVYBYROUTE", 0.95);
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

double AmerHullDepotRater::rateExcessByAge(const AmerHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEPOT.EXCESSBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullDepotRater::rateReserveForPeril(const AmerHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEPOT.RESERVEFORPERIL", 0.95);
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

double AmerHullDepotRater::rateBrokerage(const AmerHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEPOT.BROKERAGE", 1.10);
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

double AmerHullDepotRater::rateBrokerageByAge(const AmerHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEPOT.BROKERAGEBYAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullDepotRater::rateLoadingForTerm(const AmerHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEPOT.LOADINGFORTERM", 0.85);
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

double AmerHullDepotRater::rateLoading(const AmerHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEPOT.LOADING", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullDepotRater::rateLevyByAge(const AmerHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEPOT.LEVYBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullDepotRater::rateSurchargeForTerm(const AmerHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEPOT.SURCHARGEFORTERM", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
