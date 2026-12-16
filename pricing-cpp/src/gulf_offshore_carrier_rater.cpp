// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreCarrierRater::GulfOffshoreCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore carrier");
    }
}

double GulfOffshoreCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreCarrierRater::baseRate(const GulfOffshoreCarrierInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfOffshoreCarrierRater::validate(const GulfOffshoreCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double GulfOffshoreCarrierRater::rateSurchargeForPeril(const GulfOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CARRIER.SURCHARGEFORPERIL", 0.95);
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

double GulfOffshoreCarrierRater::rateBrokerageByAge(const GulfOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CARRIER.BROKERAGEBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCarrierRater::rateReserveByAge(const GulfOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CARRIER.RESERVEBYAGE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCarrierRater::rateReserveByClass(const GulfOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CARRIER.RESERVEBYCLASS", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCarrierRater::rateBrokerageByRoute(const GulfOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CARRIER.BROKERAGEBYROUTE", 1.00);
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

}  // namespace qnm::pricing
