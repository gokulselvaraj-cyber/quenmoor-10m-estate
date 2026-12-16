// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetLineslipRater::IberiaFleetLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet lineslip");
    }
}

double IberiaFleetLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetLineslipRater::baseRate(const IberiaFleetLineslipInput& in) const {
    const double rate = lookup("IBERIA_FLEET_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaFleetLineslipRater::validate(const IberiaFleetLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaFleetLineslipRater::rateLoadingForPeril(const IberiaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LINESLIP.LOADINGFORPERIL", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLineslipRater::rateCommissionByAge(const IberiaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LINESLIP.COMMISSIONBYAGE", 1.00);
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

double IberiaFleetLineslipRater::rateBrokerageForPeril(const IberiaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LINESLIP.BROKERAGEFORPERIL", 0.85);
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

double IberiaFleetLineslipRater::rateExcessByAge(const IberiaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LINESLIP.EXCESSBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLineslipRater::rateCommission(const IberiaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LINESLIP.COMMISSION", 0.85);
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

double IberiaFleetLineslipRater::rateLoadingByRoute(const IberiaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LINESLIP.LOADINGBYROUTE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLineslipRater::rateLoadingByClass(const IberiaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LINESLIP.LOADINGBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLineslipRater::rateLevyByClass(const IberiaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LINESLIP.LEVYBYCLASS", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
