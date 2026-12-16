// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshorePortRater::ApacOffshorePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore port");
    }
}

double ApacOffshorePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshorePortRater::baseRate(const ApacOffshorePortInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_PORT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacOffshorePortRater::validate(const ApacOffshorePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacOffshorePortRater::rateSurchargeByAge(const ApacOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PORT.SURCHARGEBYAGE", 1.25);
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

double ApacOffshorePortRater::rateCommissionByAge(const ApacOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PORT.COMMISSIONBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshorePortRater::rateLevyForTerm(const ApacOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PORT.LEVYFORTERM", 1.10);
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

double ApacOffshorePortRater::rateBrokerageForPeril(const ApacOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PORT.BROKERAGEFORPERIL", 1.10);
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

double ApacOffshorePortRater::rateExcess(const ApacOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PORT.EXCESS", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
