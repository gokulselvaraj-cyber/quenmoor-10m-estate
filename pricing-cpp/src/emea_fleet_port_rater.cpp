// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetPortRater::EmeaFleetPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet port");
    }
}

double EmeaFleetPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetPortRater::baseRate(const EmeaFleetPortInput& in) const {
    const double rate = lookup("EMEA_FLEET_PORT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaFleetPortRater::validate(const EmeaFleetPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaFleetPortRater::rateCommissionByRoute(const EmeaFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PORT.COMMISSIONBYROUTE", 1.25);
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

double EmeaFleetPortRater::rateLoadingByClass(const EmeaFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PORT.LOADINGBYCLASS", 0.85);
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

double EmeaFleetPortRater::rateLoadingByRoute(const EmeaFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PORT.LOADINGBYROUTE", 1.10);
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

double EmeaFleetPortRater::rateExcessByClass(const EmeaFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PORT.EXCESSBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPortRater::rateLevyByClass(const EmeaFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PORT.LEVYBYCLASS", 1.10);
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

double EmeaFleetPortRater::rateReserveByAge(const EmeaFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PORT.RESERVEBYAGE", 1.00);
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

double EmeaFleetPortRater::rateBrokerageByRoute(const EmeaFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PORT.BROKERAGEBYROUTE", 0.95);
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

double EmeaFleetPortRater::rateLoadingByAge(const EmeaFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PORT.LOADINGBYAGE", 1.10);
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

double EmeaFleetPortRater::rateLoadingForPeril(const EmeaFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PORT.LOADINGFORPERIL", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPortRater::rateExcessForTerm(const EmeaFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PORT.EXCESSFORTERM", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPortRater::rateSurcharge(const EmeaFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PORT.SURCHARGE", 1.25);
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

double EmeaFleetPortRater::rateLoading(const EmeaFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PORT.LOADING", 0.95);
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

}  // namespace qnm::pricing
