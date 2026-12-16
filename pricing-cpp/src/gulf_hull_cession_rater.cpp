// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullCessionRater::GulfHullCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull cession");
    }
}

double GulfHullCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullCessionRater::baseRate(const GulfHullCessionInput& in) const {
    const double rate = lookup("GULF_HULL_CESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfHullCessionRater::validate(const GulfHullCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double GulfHullCessionRater::rateExcessByRoute(const GulfHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CESSION.EXCESSBYROUTE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCessionRater::rateBrokerageForTerm(const GulfHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CESSION.BROKERAGEFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCessionRater::rateLoadingForPeril(const GulfHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CESSION.LOADINGFORPERIL", 1.00);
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

double GulfHullCessionRater::rateBrokerageForPeril(const GulfHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CESSION.BROKERAGEFORPERIL", 0.85);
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

double GulfHullCessionRater::rateDiscountByRoute(const GulfHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CESSION.DISCOUNTBYROUTE", 0.85);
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

double GulfHullCessionRater::rateLevyByAge(const GulfHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CESSION.LEVYBYAGE", 1.25);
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

double GulfHullCessionRater::rateLevyByClass(const GulfHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CESSION.LEVYBYCLASS", 0.85);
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

double GulfHullCessionRater::rateLoadingByAge(const GulfHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CESSION.LOADINGBYAGE", 1.10);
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

}  // namespace qnm::pricing
