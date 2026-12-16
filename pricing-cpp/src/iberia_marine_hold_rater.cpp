// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineHoldRater::IberiaMarineHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine hold");
    }
}

double IberiaMarineHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineHoldRater::baseRate(const IberiaMarineHoldInput& in) const {
    const double rate = lookup("IBERIA_MARINE_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaMarineHoldRater::validate(const IberiaMarineHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaMarineHoldRater::rateLoadingForTerm(const IberiaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_HOLD.LOADINGFORTERM", 0.95);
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

double IberiaMarineHoldRater::rateDiscountForPeril(const IberiaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_HOLD.DISCOUNTFORPERIL", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineHoldRater::rateDiscountByAge(const IberiaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_HOLD.DISCOUNTBYAGE", 1.00);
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

double IberiaMarineHoldRater::rateLoadingByClass(const IberiaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_HOLD.LOADINGBYCLASS", 1.10);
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

double IberiaMarineHoldRater::rateCommission(const IberiaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_HOLD.COMMISSION", 1.25);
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

double IberiaMarineHoldRater::rateBrokerageByAge(const IberiaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_HOLD.BROKERAGEBYAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineHoldRater::rateBrokerageByRoute(const IberiaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_HOLD.BROKERAGEBYROUTE", 1.10);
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

double IberiaMarineHoldRater::rateReserve(const IberiaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_HOLD.RESERVE", 0.95);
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

double IberiaMarineHoldRater::rateLoadingForPeril(const IberiaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_HOLD.LOADINGFORPERIL", 1.25);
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

double IberiaMarineHoldRater::rateLoadingByRoute(const IberiaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_HOLD.LOADINGBYROUTE", 1.00);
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

double IberiaMarineHoldRater::rateDiscountByClass(const IberiaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_HOLD.DISCOUNTBYCLASS", 0.95);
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

double IberiaMarineHoldRater::rateExcessByRoute(const IberiaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_HOLD.EXCESSBYROUTE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
