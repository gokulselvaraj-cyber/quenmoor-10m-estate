// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullContainerRater::AmerHullContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull container");
    }
}

double AmerHullContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullContainerRater::baseRate(const AmerHullContainerInput& in) const {
    const double rate = lookup("AMER_HULL_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerHullContainerRater::validate(const AmerHullContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerHullContainerRater::rateSurchargeForPeril(const AmerHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONTAINER.SURCHARGEFORPERIL", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullContainerRater::rateReserveByRoute(const AmerHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONTAINER.RESERVEBYROUTE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullContainerRater::rateLoading(const AmerHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONTAINER.LOADING", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullContainerRater::rateBrokerage(const AmerHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONTAINER.BROKERAGE", 0.95);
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

double AmerHullContainerRater::rateSurchargeByClass(const AmerHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONTAINER.SURCHARGEBYCLASS", 1.00);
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

double AmerHullContainerRater::rateBrokerageForPeril(const AmerHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONTAINER.BROKERAGEFORPERIL", 1.10);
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

double AmerHullContainerRater::rateExcessForTerm(const AmerHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONTAINER.EXCESSFORTERM", 0.95);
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

double AmerHullContainerRater::rateCommissionByRoute(const AmerHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONTAINER.COMMISSIONBYROUTE", 1.25);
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

double AmerHullContainerRater::rateReserveForPeril(const AmerHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONTAINER.RESERVEFORPERIL", 1.10);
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

double AmerHullContainerRater::rateLoadingByRoute(const AmerHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CONTAINER.LOADINGBYROUTE", 1.10);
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
