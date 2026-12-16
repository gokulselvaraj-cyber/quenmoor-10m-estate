// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerAdjusterRater::NordicBrokerAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker adjuster");
    }
}

double NordicBrokerAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerAdjusterRater::baseRate(const NordicBrokerAdjusterInput& in) const {
    const double rate = lookup("NORDIC_BROKER_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicBrokerAdjusterRater::validate(const NordicBrokerAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicBrokerAdjusterRater::rateExcessForPeril(const NordicBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ADJUSTER.EXCESSFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAdjusterRater::rateSurchargeByAge(const NordicBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ADJUSTER.SURCHARGEBYAGE", 1.25);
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

double NordicBrokerAdjusterRater::rateDiscount(const NordicBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ADJUSTER.DISCOUNT", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAdjusterRater::rateBrokerageByAge(const NordicBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ADJUSTER.BROKERAGEBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAdjusterRater::rateExcessByRoute(const NordicBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ADJUSTER.EXCESSBYROUTE", 1.10);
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

}  // namespace qnm::pricing
