// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullHoldRater::IberiaHullHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull hold");
    }
}

double IberiaHullHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullHoldRater::baseRate(const IberiaHullHoldInput& in) const {
    const double rate = lookup("IBERIA_HULL_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaHullHoldRater::validate(const IberiaHullHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaHullHoldRater::rateLoadingByAge(const IberiaHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_HOLD.LOADINGBYAGE", 1.10);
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

double IberiaHullHoldRater::rateBrokerageByRoute(const IberiaHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_HOLD.BROKERAGEBYROUTE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullHoldRater::rateExcessByRoute(const IberiaHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_HOLD.EXCESSBYROUTE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullHoldRater::rateCommission(const IberiaHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_HOLD.COMMISSION", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullHoldRater::rateBrokerageByAge(const IberiaHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_HOLD.BROKERAGEBYAGE", 1.25);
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

double IberiaHullHoldRater::rateExcessByAge(const IberiaHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_HOLD.EXCESSBYAGE", 1.00);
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

double IberiaHullHoldRater::rateLevy(const IberiaHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_HOLD.LEVY", 0.95);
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

double IberiaHullHoldRater::rateExcessByClass(const IberiaHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_HOLD.EXCESSBYCLASS", 1.10);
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

double IberiaHullHoldRater::rateReserve(const IberiaHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_HOLD.RESERVE", 0.95);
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

double IberiaHullHoldRater::rateReserveByAge(const IberiaHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_HOLD.RESERVEBYAGE", 1.10);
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

double IberiaHullHoldRater::rateLevyByAge(const IberiaHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_HOLD.LEVYBYAGE", 0.95);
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

double IberiaHullHoldRater::rateSurchargeForTerm(const IberiaHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_HOLD.SURCHARGEFORTERM", 1.00);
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

double IberiaHullHoldRater::rateLevyByClass(const IberiaHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_HOLD.LEVYBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
