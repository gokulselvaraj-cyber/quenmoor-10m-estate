// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectPortRater::ApacProjectPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project port");
    }
}

double ApacProjectPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectPortRater::baseRate(const ApacProjectPortInput& in) const {
    const double rate = lookup("APAC_PROJECT_PORT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacProjectPortRater::validate(const ApacProjectPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacProjectPortRater::rateLoadingForTerm(const ApacProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PORT.LOADINGFORTERM", 1.00);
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

double ApacProjectPortRater::rateBrokerageByClass(const ApacProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PORT.BROKERAGEBYCLASS", 0.95);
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

double ApacProjectPortRater::rateExcessByClass(const ApacProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PORT.EXCESSBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectPortRater::rateLevyForTerm(const ApacProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PORT.LEVYFORTERM", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectPortRater::rateBrokerageByRoute(const ApacProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PORT.BROKERAGEBYROUTE", 1.25);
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

double ApacProjectPortRater::rateReserveForTerm(const ApacProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PORT.RESERVEFORTERM", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectPortRater::rateDiscountByRoute(const ApacProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PORT.DISCOUNTBYROUTE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectPortRater::rateDiscountByClass(const ApacProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PORT.DISCOUNTBYCLASS", 1.25);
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

}  // namespace qnm::pricing
