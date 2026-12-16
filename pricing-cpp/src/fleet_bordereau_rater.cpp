// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetBordereauRater::FleetBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet bordereau");
    }
}

double FleetBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetBordereauRater::baseRate(const FleetBordereauInput& in) const {
    const double rate = lookup("FLEET_BORDEREAU.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> FleetBordereauRater::validate(const FleetBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double FleetBordereauRater::rateLoadingForTerm(const FleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_BORDEREAU.LOADINGFORTERM", 1.25);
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

double FleetBordereauRater::rateCommissionByClass(const FleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_BORDEREAU.COMMISSIONBYCLASS", 0.95);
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

double FleetBordereauRater::rateBrokerageByRoute(const FleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_BORDEREAU.BROKERAGEBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetBordereauRater::rateExcessForPeril(const FleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_BORDEREAU.EXCESSFORPERIL", 1.25);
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

double FleetBordereauRater::rateExcess(const FleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_BORDEREAU.EXCESS", 0.85);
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

double FleetBordereauRater::rateExcessByClass(const FleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_BORDEREAU.EXCESSBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
