// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsurancePortRater::ApacReinsurancePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance port");
    }
}

double ApacReinsurancePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsurancePortRater::baseRate(const ApacReinsurancePortInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_PORT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacReinsurancePortRater::validate(const ApacReinsurancePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacReinsurancePortRater::rateBrokerageForTerm(const ApacReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PORT.BROKERAGEFORTERM", 1.00);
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

double ApacReinsurancePortRater::rateBrokerageByClass(const ApacReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PORT.BROKERAGEBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsurancePortRater::rateBrokerageForPeril(const ApacReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PORT.BROKERAGEFORPERIL", 1.25);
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

double ApacReinsurancePortRater::rateSurchargeByRoute(const ApacReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PORT.SURCHARGEBYROUTE", 0.95);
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

double ApacReinsurancePortRater::rateLevyByRoute(const ApacReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PORT.LEVYBYROUTE", 1.25);
    if (in.container_count > 25000000) {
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
