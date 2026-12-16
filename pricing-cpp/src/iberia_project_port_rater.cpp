// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectPortRater::IberiaProjectPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project port");
    }
}

double IberiaProjectPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectPortRater::baseRate(const IberiaProjectPortInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaProjectPortRater::validate(const IberiaProjectPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaProjectPortRater::rateBrokerageByRoute(const IberiaProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PORT.BROKERAGEBYROUTE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPortRater::rateDiscountByRoute(const IberiaProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PORT.DISCOUNTBYROUTE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPortRater::rateDiscountByAge(const IberiaProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PORT.DISCOUNTBYAGE", 1.25);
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

double IberiaProjectPortRater::rateBrokerageForTerm(const IberiaProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PORT.BROKERAGEFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPortRater::rateSurchargeByRoute(const IberiaProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PORT.SURCHARGEBYROUTE", 1.10);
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

double IberiaProjectPortRater::rateExcessForTerm(const IberiaProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PORT.EXCESSFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPortRater::rateLevyByClass(const IberiaProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PORT.LEVYBYCLASS", 0.85);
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

}  // namespace qnm::pricing
