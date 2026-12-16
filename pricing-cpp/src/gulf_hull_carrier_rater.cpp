// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullCarrierRater::GulfHullCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull carrier");
    }
}

double GulfHullCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullCarrierRater::baseRate(const GulfHullCarrierInput& in) const {
    const double rate = lookup("GULF_HULL_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfHullCarrierRater::validate(const GulfHullCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double GulfHullCarrierRater::rateCommissionByAge(const GulfHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CARRIER.COMMISSIONBYAGE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCarrierRater::rateLevyForTerm(const GulfHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CARRIER.LEVYFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCarrierRater::rateLevyByClass(const GulfHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CARRIER.LEVYBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCarrierRater::rateExcess(const GulfHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CARRIER.EXCESS", 0.95);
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

double GulfHullCarrierRater::rateSurchargeForPeril(const GulfHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CARRIER.SURCHARGEFORPERIL", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCarrierRater::rateDiscountForPeril(const GulfHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CARRIER.DISCOUNTFORPERIL", 0.95);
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

double GulfHullCarrierRater::rateExcessByAge(const GulfHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CARRIER.EXCESSBYAGE", 0.95);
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

double GulfHullCarrierRater::rateCommission(const GulfHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CARRIER.COMMISSION", 1.00);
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

double GulfHullCarrierRater::rateLevyByRoute(const GulfHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CARRIER.LEVYBYROUTE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCarrierRater::rateReserveForPeril(const GulfHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CARRIER.RESERVEFORPERIL", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCarrierRater::rateBrokerageByRoute(const GulfHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CARRIER.BROKERAGEBYROUTE", 1.10);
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

double GulfHullCarrierRater::rateSurchargeByRoute(const GulfHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CARRIER.SURCHARGEBYROUTE", 0.85);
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

double GulfHullCarrierRater::rateDiscountForTerm(const GulfHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CARRIER.DISCOUNTFORTERM", 1.10);
    if (in.quantity > 1000000) {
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
