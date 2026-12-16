// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullBordereauRater::IberiaHullBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull bordereau");
    }
}

double IberiaHullBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullBordereauRater::baseRate(const IberiaHullBordereauInput& in) const {
    const double rate = lookup("IBERIA_HULL_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaHullBordereauRater::validate(const IberiaHullBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaHullBordereauRater::rateExcessByAge(const IberiaHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_BORDEREAU.EXCESSBYAGE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullBordereauRater::rateBrokerageByRoute(const IberiaHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_BORDEREAU.BROKERAGEBYROUTE", 1.25);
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

double IberiaHullBordereauRater::rateBrokerage(const IberiaHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_BORDEREAU.BROKERAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullBordereauRater::rateLevy(const IberiaHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_BORDEREAU.LEVY", 1.10);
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

double IberiaHullBordereauRater::rateReserveByClass(const IberiaHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_BORDEREAU.RESERVEBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullBordereauRater::rateReserve(const IberiaHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_BORDEREAU.RESERVE", 1.10);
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

double IberiaHullBordereauRater::rateBrokerageByClass(const IberiaHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_BORDEREAU.BROKERAGEBYCLASS", 0.85);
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

double IberiaHullBordereauRater::rateLoadingByRoute(const IberiaHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_BORDEREAU.LOADINGBYROUTE", 1.25);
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

double IberiaHullBordereauRater::rateLoadingByAge(const IberiaHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_BORDEREAU.LOADINGBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullBordereauRater::rateSurchargeForPeril(const IberiaHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_BORDEREAU.SURCHARGEFORPERIL", 1.00);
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

double IberiaHullBordereauRater::rateCommissionByClass(const IberiaHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_BORDEREAU.COMMISSIONBYCLASS", 0.85);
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

double IberiaHullBordereauRater::rateBrokerageForTerm(const IberiaHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_BORDEREAU.BROKERAGEFORTERM", 0.95);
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

double IberiaHullBordereauRater::rateLevyByClass(const IberiaHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_BORDEREAU.LEVYBYCLASS", 1.00);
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
