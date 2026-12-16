// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_reinsurance_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicReinsurancePortRater::NordicReinsurancePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic reinsurance port");
    }
}

double NordicReinsurancePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicReinsurancePortRater::baseRate(const NordicReinsurancePortInput& in) const {
    const double rate = lookup("NORDIC_REINSURANCE_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicReinsurancePortRater::validate(const NordicReinsurancePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double NordicReinsurancePortRater::rateDiscountByRoute(const NordicReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_PORT.DISCOUNTBYROUTE", 0.95);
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

double NordicReinsurancePortRater::rateBrokerageByClass(const NordicReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_PORT.BROKERAGEBYCLASS", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsurancePortRater::rateDiscountByClass(const NordicReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_PORT.DISCOUNTBYCLASS", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsurancePortRater::rateDiscount(const NordicReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_PORT.DISCOUNT", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsurancePortRater::rateBrokerageByAge(const NordicReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_PORT.BROKERAGEBYAGE", 1.00);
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

}  // namespace qnm::pricing
