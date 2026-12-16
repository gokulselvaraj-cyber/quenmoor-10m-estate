// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitCarrierRater::AmerTransitCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit carrier");
    }
}

double AmerTransitCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitCarrierRater::baseRate(const AmerTransitCarrierInput& in) const {
    const double rate = lookup("AMER_TRANSIT_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerTransitCarrierRater::validate(const AmerTransitCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerTransitCarrierRater::rateExcessByRoute(const AmerTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CARRIER.EXCESSBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCarrierRater::rateSurchargeForPeril(const AmerTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CARRIER.SURCHARGEFORPERIL", 1.10);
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

double AmerTransitCarrierRater::rateLoadingByClass(const AmerTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CARRIER.LOADINGBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCarrierRater::rateSurchargeByAge(const AmerTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CARRIER.SURCHARGEBYAGE", 1.00);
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

double AmerTransitCarrierRater::rateCommissionByAge(const AmerTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CARRIER.COMMISSIONBYAGE", 0.95);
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

double AmerTransitCarrierRater::rateBrokerageByClass(const AmerTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CARRIER.BROKERAGEBYCLASS", 0.95);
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

double AmerTransitCarrierRater::rateBrokerageByRoute(const AmerTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CARRIER.BROKERAGEBYROUTE", 1.25);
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

}  // namespace qnm::pricing
