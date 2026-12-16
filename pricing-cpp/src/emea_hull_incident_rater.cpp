// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullIncidentRater::EmeaHullIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull incident");
    }
}

double EmeaHullIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullIncidentRater::baseRate(const EmeaHullIncidentInput& in) const {
    const double rate = lookup("EMEA_HULL_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaHullIncidentRater::validate(const EmeaHullIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaHullIncidentRater::rateBrokerageByRoute(const EmeaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INCIDENT.BROKERAGEBYROUTE", 1.25);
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

double EmeaHullIncidentRater::rateLoadingByRoute(const EmeaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INCIDENT.LOADINGBYROUTE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullIncidentRater::rateBrokerageForPeril(const EmeaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INCIDENT.BROKERAGEFORPERIL", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullIncidentRater::rateExcessForPeril(const EmeaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INCIDENT.EXCESSFORPERIL", 1.00);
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

double EmeaHullIncidentRater::rateLevyForPeril(const EmeaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INCIDENT.LEVYFORPERIL", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullIncidentRater::rateLevyForTerm(const EmeaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INCIDENT.LEVYFORTERM", 0.95);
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

double EmeaHullIncidentRater::rateExcess(const EmeaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INCIDENT.EXCESS", 1.10);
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

double EmeaHullIncidentRater::rateBrokerage(const EmeaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INCIDENT.BROKERAGE", 1.10);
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

double EmeaHullIncidentRater::rateDiscount(const EmeaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INCIDENT.DISCOUNT", 1.00);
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

}  // namespace qnm::pricing
