// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetAdjusterRater::IberiaFleetAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet adjuster");
    }
}

double IberiaFleetAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetAdjusterRater::baseRate(const IberiaFleetAdjusterInput& in) const {
    const double rate = lookup("IBERIA_FLEET_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaFleetAdjusterRater::validate(const IberiaFleetAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaFleetAdjusterRater::rateBrokerageByClass(const IberiaFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ADJUSTER.BROKERAGEBYCLASS", 0.95);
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

double IberiaFleetAdjusterRater::rateLevyForTerm(const IberiaFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ADJUSTER.LEVYFORTERM", 1.10);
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

double IberiaFleetAdjusterRater::rateBrokerageByAge(const IberiaFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ADJUSTER.BROKERAGEBYAGE", 1.00);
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

double IberiaFleetAdjusterRater::rateDiscountByAge(const IberiaFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ADJUSTER.DISCOUNTBYAGE", 0.95);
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

double IberiaFleetAdjusterRater::rateSurchargeByAge(const IberiaFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ADJUSTER.SURCHARGEBYAGE", 0.95);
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

double IberiaFleetAdjusterRater::rateBrokerageByRoute(const IberiaFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ADJUSTER.BROKERAGEBYROUTE", 1.10);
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

double IberiaFleetAdjusterRater::rateExcessByAge(const IberiaFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ADJUSTER.EXCESSBYAGE", 1.10);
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

double IberiaFleetAdjusterRater::rateDiscountForTerm(const IberiaFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ADJUSTER.DISCOUNTFORTERM", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAdjusterRater::rateReserveByAge(const IberiaFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ADJUSTER.RESERVEBYAGE", 0.85);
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

}  // namespace qnm::pricing
