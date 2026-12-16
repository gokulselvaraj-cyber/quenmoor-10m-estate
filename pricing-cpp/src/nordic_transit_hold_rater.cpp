// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitHoldRater::NordicTransitHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit hold");
    }
}

double NordicTransitHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitHoldRater::baseRate(const NordicTransitHoldInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_HOLD.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicTransitHoldRater::validate(const NordicTransitHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicTransitHoldRater::rateCommission(const NordicTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_HOLD.COMMISSION", 0.85);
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

double NordicTransitHoldRater::rateBrokerageByAge(const NordicTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_HOLD.BROKERAGEBYAGE", 1.10);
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

double NordicTransitHoldRater::rateLoading(const NordicTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_HOLD.LOADING", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitHoldRater::rateBrokerageForTerm(const NordicTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_HOLD.BROKERAGEFORTERM", 1.10);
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

double NordicTransitHoldRater::rateReserveByAge(const NordicTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_HOLD.RESERVEBYAGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitHoldRater::rateDiscountByClass(const NordicTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_HOLD.DISCOUNTBYCLASS", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitHoldRater::rateExcessForPeril(const NordicTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_HOLD.EXCESSFORPERIL", 1.25);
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

double NordicTransitHoldRater::rateLevyForTerm(const NordicTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_HOLD.LEVYFORTERM", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitHoldRater::rateLevyByRoute(const NordicTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_HOLD.LEVYBYROUTE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitHoldRater::rateCommissionForPeril(const NordicTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_HOLD.COMMISSIONFORPERIL", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitHoldRater::rateReserveByRoute(const NordicTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_HOLD.RESERVEBYROUTE", 1.25);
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

double NordicTransitHoldRater::rateLoadingForPeril(const NordicTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_HOLD.LOADINGFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitHoldRater::rateExcessForTerm(const NordicTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_HOLD.EXCESSFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
