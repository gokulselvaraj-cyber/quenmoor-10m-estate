// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitCarrierRater::NordicTransitCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit carrier");
    }
}

double NordicTransitCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitCarrierRater::baseRate(const NordicTransitCarrierInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_CARRIER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicTransitCarrierRater::validate(const NordicTransitCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicTransitCarrierRater::rateBrokerageByRoute(const NordicTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CARRIER.BROKERAGEBYROUTE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCarrierRater::rateCommissionByRoute(const NordicTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CARRIER.COMMISSIONBYROUTE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCarrierRater::rateLoading(const NordicTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CARRIER.LOADING", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCarrierRater::rateExcessForTerm(const NordicTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CARRIER.EXCESSFORTERM", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
