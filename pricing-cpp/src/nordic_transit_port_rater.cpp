// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitPortRater::NordicTransitPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit port");
    }
}

double NordicTransitPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitPortRater::baseRate(const NordicTransitPortInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_PORT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicTransitPortRater::validate(const NordicTransitPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicTransitPortRater::rateReserveByRoute(const NordicTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PORT.RESERVEBYROUTE", 1.10);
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

double NordicTransitPortRater::rateExcessByRoute(const NordicTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PORT.EXCESSBYROUTE", 1.10);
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

double NordicTransitPortRater::rateBrokerageByAge(const NordicTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PORT.BROKERAGEBYAGE", 0.95);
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

double NordicTransitPortRater::rateExcessByClass(const NordicTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PORT.EXCESSBYCLASS", 1.00);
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

double NordicTransitPortRater::rateCommissionByClass(const NordicTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PORT.COMMISSIONBYCLASS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPortRater::rateLoadingByAge(const NordicTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PORT.LOADINGBYAGE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPortRater::rateCommissionForPeril(const NordicTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PORT.COMMISSIONFORPERIL", 1.00);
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

double NordicTransitPortRater::rateDiscountByClass(const NordicTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PORT.DISCOUNTBYCLASS", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPortRater::rateLoadingByRoute(const NordicTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PORT.LOADINGBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
