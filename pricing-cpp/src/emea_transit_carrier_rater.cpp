// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitCarrierRater::EmeaTransitCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit carrier");
    }
}

double EmeaTransitCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitCarrierRater::baseRate(const EmeaTransitCarrierInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_CARRIER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaTransitCarrierRater::validate(const EmeaTransitCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaTransitCarrierRater::rateCommission(const EmeaTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CARRIER.COMMISSION", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCarrierRater::rateCommissionByRoute(const EmeaTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CARRIER.COMMISSIONBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCarrierRater::rateLoadingByRoute(const EmeaTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CARRIER.LOADINGBYROUTE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCarrierRater::rateBrokerageByClass(const EmeaTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CARRIER.BROKERAGEBYCLASS", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
