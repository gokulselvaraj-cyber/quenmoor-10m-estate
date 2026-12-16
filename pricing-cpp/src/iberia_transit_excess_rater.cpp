// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitExcessRater::IberiaTransitExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit excess");
    }
}

double IberiaTransitExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitExcessRater::baseRate(const IberiaTransitExcessInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> IberiaTransitExcessRater::validate(const IberiaTransitExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaTransitExcessRater::rateReserveForTerm(const IberiaTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXCESS.RESERVEFORTERM", 1.10);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitExcessRater::rateBrokerageForTerm(const IberiaTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXCESS.BROKERAGEFORTERM", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitExcessRater::rateSurchargeByRoute(const IberiaTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXCESS.SURCHARGEBYROUTE", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitExcessRater::rateReserveByAge(const IberiaTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXCESS.RESERVEBYAGE", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
