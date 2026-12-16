// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitCommissionRater::NordicTransitCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit commission");
    }
}

double NordicTransitCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitCommissionRater::baseRate(const NordicTransitCommissionInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicTransitCommissionRater::validate(const NordicTransitCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicTransitCommissionRater::rateReserve(const NordicTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COMMISSION.RESERVE", 0.95);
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

double NordicTransitCommissionRater::rateSurchargeForPeril(const NordicTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COMMISSION.SURCHARGEFORPERIL", 0.95);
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

double NordicTransitCommissionRater::rateReserveByClass(const NordicTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COMMISSION.RESERVEBYCLASS", 0.95);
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

double NordicTransitCommissionRater::rateLoadingByRoute(const NordicTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COMMISSION.LOADINGBYROUTE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCommissionRater::rateBrokerageForTerm(const NordicTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COMMISSION.BROKERAGEFORTERM", 0.95);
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

double NordicTransitCommissionRater::rateLoadingByClass(const NordicTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COMMISSION.LOADINGBYCLASS", 1.10);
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

}  // namespace qnm::pricing
