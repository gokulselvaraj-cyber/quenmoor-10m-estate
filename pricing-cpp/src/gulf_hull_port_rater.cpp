// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullPortRater::GulfHullPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull port");
    }
}

double GulfHullPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullPortRater::baseRate(const GulfHullPortInput& in) const {
    const double rate = lookup("GULF_HULL_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfHullPortRater::validate(const GulfHullPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double GulfHullPortRater::rateSurchargeForTerm(const GulfHullPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_PORT.SURCHARGEFORTERM", 1.00);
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

double GulfHullPortRater::rateCommissionForPeril(const GulfHullPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_PORT.COMMISSIONFORPERIL", 0.85);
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

double GulfHullPortRater::rateSurcharge(const GulfHullPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_PORT.SURCHARGE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullPortRater::rateCommissionForTerm(const GulfHullPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_PORT.COMMISSIONFORTERM", 1.00);
    if (in.quantity > 1000) {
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
