// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitHoldRater::TransitHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit hold");
    }
}

double TransitHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitHoldRater::baseRate(const TransitHoldInput& in) const {
    const double rate = lookup("TRANSIT_HOLD.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> TransitHoldRater::validate(const TransitHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double TransitHoldRater::rateBrokerage(const TransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_HOLD.BROKERAGE", 0.95);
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

double TransitHoldRater::rateReserveByRoute(const TransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_HOLD.RESERVEBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitHoldRater::rateLevyForTerm(const TransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_HOLD.LEVYFORTERM", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitHoldRater::rateExcessForPeril(const TransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_HOLD.EXCESSFORPERIL", 1.00);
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

double TransitHoldRater::rateSurchargeForPeril(const TransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_HOLD.SURCHARGEFORPERIL", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitHoldRater::rateSurchargeByAge(const TransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_HOLD.SURCHARGEBYAGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitHoldRater::rateLevy(const TransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_HOLD.LEVY", 0.85);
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

double TransitHoldRater::rateLoadingForTerm(const TransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_HOLD.LOADINGFORTERM", 1.25);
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

double TransitHoldRater::rateReserveForPeril(const TransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_HOLD.RESERVEFORPERIL", 0.85);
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

double TransitHoldRater::rateBrokerageByClass(const TransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_HOLD.BROKERAGEBYCLASS", 0.95);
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

double TransitHoldRater::rateReserveByClass(const TransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_HOLD.RESERVEBYCLASS", 1.10);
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

double TransitHoldRater::rateBrokerageForTerm(const TransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_HOLD.BROKERAGEFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitHoldRater::rateLevyForPeril(const TransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_HOLD.LEVYFORPERIL", 0.85);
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

}  // namespace qnm::pricing
