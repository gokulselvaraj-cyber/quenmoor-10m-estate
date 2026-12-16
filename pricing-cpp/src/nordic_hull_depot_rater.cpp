// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullDepotRater::NordicHullDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull depot");
    }
}

double NordicHullDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullDepotRater::baseRate(const NordicHullDepotInput& in) const {
    const double rate = lookup("NORDIC_HULL_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicHullDepotRater::validate(const NordicHullDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicHullDepotRater::rateLevyForPeril(const NordicHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEPOT.LEVYFORPERIL", 0.85);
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

double NordicHullDepotRater::rateBrokerageByRoute(const NordicHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEPOT.BROKERAGEBYROUTE", 1.00);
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

double NordicHullDepotRater::rateDiscountByAge(const NordicHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEPOT.DISCOUNTBYAGE", 0.95);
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

double NordicHullDepotRater::rateExcessForTerm(const NordicHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEPOT.EXCESSFORTERM", 0.95);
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

double NordicHullDepotRater::rateDiscount(const NordicHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEPOT.DISCOUNT", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullDepotRater::rateBrokerage(const NordicHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEPOT.BROKERAGE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullDepotRater::rateSurcharge(const NordicHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEPOT.SURCHARGE", 0.95);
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

double NordicHullDepotRater::rateReserveForTerm(const NordicHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEPOT.RESERVEFORTERM", 0.95);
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

double NordicHullDepotRater::rateExcessByRoute(const NordicHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEPOT.EXCESSBYROUTE", 1.10);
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

double NordicHullDepotRater::rateCommissionForTerm(const NordicHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEPOT.COMMISSIONFORTERM", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
