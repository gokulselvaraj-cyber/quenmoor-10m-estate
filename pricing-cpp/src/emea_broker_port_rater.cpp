// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerPortRater::EmeaBrokerPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker port");
    }
}

double EmeaBrokerPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerPortRater::baseRate(const EmeaBrokerPortInput& in) const {
    const double rate = lookup("EMEA_BROKER_PORT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaBrokerPortRater::validate(const EmeaBrokerPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaBrokerPortRater::rateLoadingForTerm(const EmeaBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PORT.LOADINGFORTERM", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPortRater::rateCommissionForPeril(const EmeaBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PORT.COMMISSIONFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPortRater::rateLoadingByClass(const EmeaBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PORT.LOADINGBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPortRater::rateSurcharge(const EmeaBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PORT.SURCHARGE", 0.95);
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

}  // namespace qnm::pricing
