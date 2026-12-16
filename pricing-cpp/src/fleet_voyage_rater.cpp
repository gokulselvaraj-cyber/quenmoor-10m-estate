// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetVoyageRater::FleetVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet voyage");
    }
}

double FleetVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetVoyageRater::baseRate(const FleetVoyageInput& in) const {
    const double rate = lookup("FLEET_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> FleetVoyageRater::validate(const FleetVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double FleetVoyageRater::rateReserveForPeril(const FleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_VOYAGE.RESERVEFORPERIL", 0.95);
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

double FleetVoyageRater::rateBrokerageForPeril(const FleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_VOYAGE.BROKERAGEFORPERIL", 0.95);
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

double FleetVoyageRater::rateCommissionForTerm(const FleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_VOYAGE.COMMISSIONFORTERM", 0.85);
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

double FleetVoyageRater::rateReserveForTerm(const FleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_VOYAGE.RESERVEFORTERM", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetVoyageRater::rateExcess(const FleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_VOYAGE.EXCESS", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetVoyageRater::rateSurchargeForPeril(const FleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_VOYAGE.SURCHARGEFORPERIL", 1.10);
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

double FleetVoyageRater::rateSurcharge(const FleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_VOYAGE.SURCHARGE", 1.10);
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

double FleetVoyageRater::rateLoadingByClass(const FleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_VOYAGE.LOADINGBYCLASS", 0.85);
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

double FleetVoyageRater::rateExcessForTerm(const FleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_VOYAGE.EXCESSFORTERM", 1.10);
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

}  // namespace qnm::pricing
