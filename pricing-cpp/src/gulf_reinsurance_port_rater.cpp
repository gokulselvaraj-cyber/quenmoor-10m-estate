// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsurancePortRater::GulfReinsurancePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance port");
    }
}

double GulfReinsurancePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsurancePortRater::baseRate(const GulfReinsurancePortInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_PORT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfReinsurancePortRater::validate(const GulfReinsurancePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double GulfReinsurancePortRater::rateBrokerageByAge(const GulfReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PORT.BROKERAGEBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsurancePortRater::rateReserveByClass(const GulfReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PORT.RESERVEBYCLASS", 0.95);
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

double GulfReinsurancePortRater::rateBrokerage(const GulfReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PORT.BROKERAGE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsurancePortRater::rateExcessByClass(const GulfReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PORT.EXCESSBYCLASS", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsurancePortRater::rateDiscountByAge(const GulfReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PORT.DISCOUNTBYAGE", 0.85);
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

double GulfReinsurancePortRater::rateLoadingForTerm(const GulfReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PORT.LOADINGFORTERM", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsurancePortRater::rateLoadingByRoute(const GulfReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PORT.LOADINGBYROUTE", 1.25);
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

double GulfReinsurancePortRater::rateLevy(const GulfReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PORT.LEVY", 0.85);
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

}  // namespace qnm::pricing
