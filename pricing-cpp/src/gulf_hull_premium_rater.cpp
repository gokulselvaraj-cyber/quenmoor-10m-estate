// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullPremiumRater::GulfHullPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull premium");
    }
}

double GulfHullPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullPremiumRater::baseRate(const GulfHullPremiumInput& in) const {
    const double rate = lookup("GULF_HULL_PREMIUM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfHullPremiumRater::validate(const GulfHullPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double GulfHullPremiumRater::rateReserveByRoute(const GulfHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_PREMIUM.RESERVEBYROUTE", 1.25);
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

double GulfHullPremiumRater::rateCommissionByAge(const GulfHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_PREMIUM.COMMISSIONBYAGE", 1.10);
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

double GulfHullPremiumRater::rateExcessByRoute(const GulfHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_PREMIUM.EXCESSBYROUTE", 1.10);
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

double GulfHullPremiumRater::rateBrokerageByRoute(const GulfHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_PREMIUM.BROKERAGEBYROUTE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullPremiumRater::rateCommissionByRoute(const GulfHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_PREMIUM.COMMISSIONBYROUTE", 1.00);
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

double GulfHullPremiumRater::rateSurchargeForTerm(const GulfHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_PREMIUM.SURCHARGEFORTERM", 0.95);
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

double GulfHullPremiumRater::rateDiscountByClass(const GulfHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_PREMIUM.DISCOUNTBYCLASS", 1.25);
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

double GulfHullPremiumRater::rateBrokerageForPeril(const GulfHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_PREMIUM.BROKERAGEFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullPremiumRater::rateSurchargeByAge(const GulfHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_PREMIUM.SURCHARGEBYAGE", 1.25);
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

double GulfHullPremiumRater::rateDiscountForTerm(const GulfHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_PREMIUM.DISCOUNTFORTERM", 1.25);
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

}  // namespace qnm::pricing
