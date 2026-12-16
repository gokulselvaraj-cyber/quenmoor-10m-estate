// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitPortRater::IberiaTransitPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit port");
    }
}

double IberiaTransitPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitPortRater::baseRate(const IberiaTransitPortInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_PORT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaTransitPortRater::validate(const IberiaTransitPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaTransitPortRater::rateDiscountForPeril(const IberiaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PORT.DISCOUNTFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPortRater::rateCommissionByRoute(const IberiaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PORT.COMMISSIONBYROUTE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPortRater::rateReserveByRoute(const IberiaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PORT.RESERVEBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPortRater::rateLoadingByAge(const IberiaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PORT.LOADINGBYAGE", 1.10);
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

double IberiaTransitPortRater::rateExcessByClass(const IberiaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PORT.EXCESSBYCLASS", 0.85);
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

double IberiaTransitPortRater::rateExcessByRoute(const IberiaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PORT.EXCESSBYROUTE", 0.95);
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

double IberiaTransitPortRater::rateCommissionForPeril(const IberiaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PORT.COMMISSIONFORPERIL", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPortRater::rateReserveForPeril(const IberiaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PORT.RESERVEFORPERIL", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPortRater::rateCommissionByClass(const IberiaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PORT.COMMISSIONBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
