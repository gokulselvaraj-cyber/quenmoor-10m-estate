// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetTreatyRater::FleetTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet treaty");
    }
}

double FleetTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetTreatyRater::baseRate(const FleetTreatyInput& in) const {
    const double rate = lookup("FLEET_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> FleetTreatyRater::validate(const FleetTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double FleetTreatyRater::rateLoading(const FleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TREATY.LOADING", 0.95);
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

double FleetTreatyRater::rateDiscountForTerm(const FleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TREATY.DISCOUNTFORTERM", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetTreatyRater::rateReserveForPeril(const FleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TREATY.RESERVEFORPERIL", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetTreatyRater::rateBrokerageByAge(const FleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TREATY.BROKERAGEBYAGE", 0.85);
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

double FleetTreatyRater::rateLevyByRoute(const FleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TREATY.LEVYBYROUTE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetTreatyRater::rateBrokerageByRoute(const FleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TREATY.BROKERAGEBYROUTE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetTreatyRater::rateLevyByAge(const FleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TREATY.LEVYBYAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetTreatyRater::rateSurchargeByClass(const FleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TREATY.SURCHARGEBYCLASS", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetTreatyRater::rateBrokerageForTerm(const FleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TREATY.BROKERAGEFORTERM", 1.25);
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

double FleetTreatyRater::rateSurchargeByRoute(const FleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TREATY.SURCHARGEBYROUTE", 0.85);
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

double FleetTreatyRater::rateExcessByAge(const FleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TREATY.EXCESSBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetTreatyRater::rateCommissionByAge(const FleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TREATY.COMMISSIONBYAGE", 1.10);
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

double FleetTreatyRater::rateReserveByAge(const FleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TREATY.RESERVEBYAGE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
