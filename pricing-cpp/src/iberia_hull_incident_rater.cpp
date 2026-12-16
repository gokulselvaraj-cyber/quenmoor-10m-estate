// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullIncidentRater::IberiaHullIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull incident");
    }
}

double IberiaHullIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullIncidentRater::baseRate(const IberiaHullIncidentInput& in) const {
    const double rate = lookup("IBERIA_HULL_INCIDENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaHullIncidentRater::validate(const IberiaHullIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaHullIncidentRater::rateExcessByAge(const IberiaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INCIDENT.EXCESSBYAGE", 1.10);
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

double IberiaHullIncidentRater::rateDiscountForPeril(const IberiaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INCIDENT.DISCOUNTFORPERIL", 0.95);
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

double IberiaHullIncidentRater::rateCommissionForPeril(const IberiaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INCIDENT.COMMISSIONFORPERIL", 1.00);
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

double IberiaHullIncidentRater::rateExcessForPeril(const IberiaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INCIDENT.EXCESSFORPERIL", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullIncidentRater::rateBrokerage(const IberiaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INCIDENT.BROKERAGE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullIncidentRater::rateCommission(const IberiaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INCIDENT.COMMISSION", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullIncidentRater::rateDiscountByRoute(const IberiaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INCIDENT.DISCOUNTBYROUTE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullIncidentRater::rateLoadingByClass(const IberiaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INCIDENT.LOADINGBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullIncidentRater::rateLoadingByRoute(const IberiaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INCIDENT.LOADINGBYROUTE", 1.00);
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

double IberiaHullIncidentRater::rateLoadingForPeril(const IberiaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INCIDENT.LOADINGFORPERIL", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullIncidentRater::rateLevyByAge(const IberiaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INCIDENT.LEVYBYAGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullIncidentRater::rateDiscount(const IberiaHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INCIDENT.DISCOUNT", 1.25);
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

}  // namespace qnm::pricing
