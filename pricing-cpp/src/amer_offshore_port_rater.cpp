// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshorePortRater::AmerOffshorePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore port");
    }
}

double AmerOffshorePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshorePortRater::baseRate(const AmerOffshorePortInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_PORT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerOffshorePortRater::validate(const AmerOffshorePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerOffshorePortRater::rateBrokerageByClass(const AmerOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PORT.BROKERAGEBYCLASS", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePortRater::rateLevyForPeril(const AmerOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PORT.LEVYFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePortRater::rateLevyByRoute(const AmerOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PORT.LEVYBYROUTE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePortRater::rateBrokerage(const AmerOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PORT.BROKERAGE", 1.25);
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

double AmerOffshorePortRater::rateSurchargeForTerm(const AmerOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PORT.SURCHARGEFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePortRater::rateReserveByAge(const AmerOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PORT.RESERVEBYAGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePortRater::rateDiscountByClass(const AmerOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PORT.DISCOUNTBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePortRater::rateDiscountByAge(const AmerOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PORT.DISCOUNTBYAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePortRater::rateCommission(const AmerOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PORT.COMMISSION", 1.00);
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

}  // namespace qnm::pricing
