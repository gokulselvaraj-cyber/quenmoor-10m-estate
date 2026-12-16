// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreIncidentRater::AmerOffshoreIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore incident");
    }
}

double AmerOffshoreIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreIncidentRater::baseRate(const AmerOffshoreIncidentInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerOffshoreIncidentRater::validate(const AmerOffshoreIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerOffshoreIncidentRater::rateCommissionByRoute(const AmerOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INCIDENT.COMMISSIONBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreIncidentRater::rateSurchargeForTerm(const AmerOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INCIDENT.SURCHARGEFORTERM", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreIncidentRater::rateReserveByClass(const AmerOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INCIDENT.RESERVEBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreIncidentRater::rateSurchargeByAge(const AmerOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INCIDENT.SURCHARGEBYAGE", 0.95);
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

double AmerOffshoreIncidentRater::rateLoading(const AmerOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INCIDENT.LOADING", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreIncidentRater::rateBrokerageByRoute(const AmerOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INCIDENT.BROKERAGEBYROUTE", 0.95);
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

}  // namespace qnm::pricing
