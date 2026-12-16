// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerLineslipRater::GulfBrokerLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker lineslip");
    }
}

double GulfBrokerLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerLineslipRater::baseRate(const GulfBrokerLineslipInput& in) const {
    const double rate = lookup("GULF_BROKER_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfBrokerLineslipRater::validate(const GulfBrokerLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfBrokerLineslipRater::rateLevy(const GulfBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_LINESLIP.LEVY", 1.00);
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

double GulfBrokerLineslipRater::rateSurchargeForPeril(const GulfBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_LINESLIP.SURCHARGEFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerLineslipRater::rateDiscountByClass(const GulfBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_LINESLIP.DISCOUNTBYCLASS", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerLineslipRater::rateSurchargeByClass(const GulfBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_LINESLIP.SURCHARGEBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerLineslipRater::rateReserve(const GulfBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_LINESLIP.RESERVE", 1.00);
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

double GulfBrokerLineslipRater::rateReserveForTerm(const GulfBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_LINESLIP.RESERVEFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerLineslipRater::rateSurchargeByAge(const GulfBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_LINESLIP.SURCHARGEBYAGE", 1.10);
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
