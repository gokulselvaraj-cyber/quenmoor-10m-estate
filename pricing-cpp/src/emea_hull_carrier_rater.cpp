// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullCarrierRater::EmeaHullCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull carrier");
    }
}

double EmeaHullCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullCarrierRater::baseRate(const EmeaHullCarrierInput& in) const {
    const double rate = lookup("EMEA_HULL_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaHullCarrierRater::validate(const EmeaHullCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaHullCarrierRater::rateLevyByClass(const EmeaHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CARRIER.LEVYBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCarrierRater::rateReserveByAge(const EmeaHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CARRIER.RESERVEBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCarrierRater::rateBrokerageByClass(const EmeaHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CARRIER.BROKERAGEBYCLASS", 0.95);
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

double EmeaHullCarrierRater::rateSurchargeByAge(const EmeaHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CARRIER.SURCHARGEBYAGE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCarrierRater::rateBrokerageForPeril(const EmeaHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CARRIER.BROKERAGEFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
