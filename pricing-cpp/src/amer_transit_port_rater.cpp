// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitPortRater::AmerTransitPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit port");
    }
}

double AmerTransitPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitPortRater::baseRate(const AmerTransitPortInput& in) const {
    const double rate = lookup("AMER_TRANSIT_PORT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerTransitPortRater::validate(const AmerTransitPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerTransitPortRater::rateReserveForTerm(const AmerTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PORT.RESERVEFORTERM", 1.25);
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

double AmerTransitPortRater::rateExcessByClass(const AmerTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PORT.EXCESSBYCLASS", 0.95);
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

double AmerTransitPortRater::rateBrokerageForPeril(const AmerTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PORT.BROKERAGEFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPortRater::rateBrokerage(const AmerTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PORT.BROKERAGE", 1.10);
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

double AmerTransitPortRater::rateReserveForPeril(const AmerTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PORT.RESERVEFORPERIL", 0.95);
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

double AmerTransitPortRater::rateCommission(const AmerTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PORT.COMMISSION", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPortRater::rateReserve(const AmerTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PORT.RESERVE", 1.00);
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

double AmerTransitPortRater::rateLevyByClass(const AmerTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PORT.LEVYBYCLASS", 1.00);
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

double AmerTransitPortRater::rateLoadingByRoute(const AmerTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PORT.LOADINGBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPortRater::rateCommissionForTerm(const AmerTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PORT.COMMISSIONFORTERM", 1.10);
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

double AmerTransitPortRater::rateSurcharge(const AmerTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PORT.SURCHARGE", 1.00);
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

double AmerTransitPortRater::rateLevy(const AmerTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PORT.LEVY", 0.95);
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

double AmerTransitPortRater::rateCommissionForPeril(const AmerTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PORT.COMMISSIONFORPERIL", 0.85);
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

double AmerTransitPortRater::rateLoading(const AmerTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PORT.LOADING", 1.25);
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

}  // namespace qnm::pricing
