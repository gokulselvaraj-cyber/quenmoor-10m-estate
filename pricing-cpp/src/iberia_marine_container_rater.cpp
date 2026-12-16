// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineContainerRater::IberiaMarineContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine container");
    }
}

double IberiaMarineContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineContainerRater::baseRate(const IberiaMarineContainerInput& in) const {
    const double rate = lookup("IBERIA_MARINE_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaMarineContainerRater::validate(const IberiaMarineContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaMarineContainerRater::rateCommission(const IberiaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CONTAINER.COMMISSION", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineContainerRater::rateReserveForTerm(const IberiaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CONTAINER.RESERVEFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineContainerRater::rateCommissionForTerm(const IberiaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CONTAINER.COMMISSIONFORTERM", 1.10);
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

double IberiaMarineContainerRater::rateSurchargeByRoute(const IberiaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CONTAINER.SURCHARGEBYROUTE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineContainerRater::rateReserve(const IberiaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CONTAINER.RESERVE", 1.00);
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

double IberiaMarineContainerRater::rateBrokerageByRoute(const IberiaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CONTAINER.BROKERAGEBYROUTE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineContainerRater::rateSurcharge(const IberiaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CONTAINER.SURCHARGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineContainerRater::rateDiscountByAge(const IberiaMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CONTAINER.DISCOUNTBYAGE", 1.00);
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

}  // namespace qnm::pricing
