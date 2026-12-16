// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerPortRater::IberiaBrokerPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker port");
    }
}

double IberiaBrokerPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerPortRater::baseRate(const IberiaBrokerPortInput& in) const {
    const double rate = lookup("IBERIA_BROKER_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaBrokerPortRater::validate(const IberiaBrokerPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaBrokerPortRater::rateBrokerageByAge(const IberiaBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PORT.BROKERAGEBYAGE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerPortRater::rateDiscountByClass(const IberiaBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PORT.DISCOUNTBYCLASS", 0.95);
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

double IberiaBrokerPortRater::rateSurchargeForTerm(const IberiaBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PORT.SURCHARGEFORTERM", 0.95);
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

double IberiaBrokerPortRater::rateCommissionByRoute(const IberiaBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PORT.COMMISSIONBYROUTE", 0.85);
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

double IberiaBrokerPortRater::rateCommissionForTerm(const IberiaBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PORT.COMMISSIONFORTERM", 1.10);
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

double IberiaBrokerPortRater::rateExcess(const IberiaBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PORT.EXCESS", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerPortRater::rateSurchargeByRoute(const IberiaBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PORT.SURCHARGEBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
