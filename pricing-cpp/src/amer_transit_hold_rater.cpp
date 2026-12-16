// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitHoldRater::AmerTransitHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit hold");
    }
}

double AmerTransitHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitHoldRater::baseRate(const AmerTransitHoldInput& in) const {
    const double rate = lookup("AMER_TRANSIT_HOLD.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerTransitHoldRater::validate(const AmerTransitHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerTransitHoldRater::rateCommissionByRoute(const AmerTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_HOLD.COMMISSIONBYROUTE", 1.25);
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

double AmerTransitHoldRater::rateLevyByClass(const AmerTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_HOLD.LEVYBYCLASS", 1.00);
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

double AmerTransitHoldRater::rateBrokerage(const AmerTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_HOLD.BROKERAGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitHoldRater::rateExcessForPeril(const AmerTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_HOLD.EXCESSFORPERIL", 0.85);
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

double AmerTransitHoldRater::rateCommissionByAge(const AmerTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_HOLD.COMMISSIONBYAGE", 0.95);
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

double AmerTransitHoldRater::rateLevyForPeril(const AmerTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_HOLD.LEVYFORPERIL", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitHoldRater::rateCommissionForPeril(const AmerTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_HOLD.COMMISSIONFORPERIL", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitHoldRater::rateDiscountByClass(const AmerTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_HOLD.DISCOUNTBYCLASS", 0.95);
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

double AmerTransitHoldRater::rateBrokerageForTerm(const AmerTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_HOLD.BROKERAGEFORTERM", 0.85);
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

}  // namespace qnm::pricing
