// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitContainerRater::GulfTransitContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit container");
    }
}

double GulfTransitContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitContainerRater::baseRate(const GulfTransitContainerInput& in) const {
    const double rate = lookup("GULF_TRANSIT_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfTransitContainerRater::validate(const GulfTransitContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double GulfTransitContainerRater::rateSurchargeForTerm(const GulfTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_CONTAINER.SURCHARGEFORTERM", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitContainerRater::rateReserveByAge(const GulfTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_CONTAINER.RESERVEBYAGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitContainerRater::rateLoadingByRoute(const GulfTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_CONTAINER.LOADINGBYROUTE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitContainerRater::rateDiscountForTerm(const GulfTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_CONTAINER.DISCOUNTFORTERM", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitContainerRater::rateBrokerageByClass(const GulfTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_CONTAINER.BROKERAGEBYCLASS", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitContainerRater::rateBrokerageForTerm(const GulfTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_CONTAINER.BROKERAGEFORTERM", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitContainerRater::rateSurchargeByRoute(const GulfTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_CONTAINER.SURCHARGEBYROUTE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
