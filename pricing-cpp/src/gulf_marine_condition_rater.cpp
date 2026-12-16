// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineConditionRater::GulfMarineConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine condition");
    }
}

double GulfMarineConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineConditionRater::baseRate(const GulfMarineConditionInput& in) const {
    const double rate = lookup("GULF_MARINE_CONDITION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfMarineConditionRater::validate(const GulfMarineConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double GulfMarineConditionRater::rateBrokerageByAge(const GulfMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CONDITION.BROKERAGEBYAGE", 1.10);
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

double GulfMarineConditionRater::rateBrokerageByRoute(const GulfMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CONDITION.BROKERAGEBYROUTE", 0.85);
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

double GulfMarineConditionRater::rateCommissionByRoute(const GulfMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CONDITION.COMMISSIONBYROUTE", 0.85);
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

double GulfMarineConditionRater::rateSurchargeForTerm(const GulfMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CONDITION.SURCHARGEFORTERM", 0.95);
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

double GulfMarineConditionRater::rateDiscountByAge(const GulfMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CONDITION.DISCOUNTBYAGE", 1.00);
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

double GulfMarineConditionRater::rateLoadingByAge(const GulfMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CONDITION.LOADINGBYAGE", 1.25);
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

double GulfMarineConditionRater::rateSurchargeByRoute(const GulfMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CONDITION.SURCHARGEBYROUTE", 0.95);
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

double GulfMarineConditionRater::rateCommission(const GulfMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CONDITION.COMMISSION", 0.85);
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

double GulfMarineConditionRater::rateLevyByClass(const GulfMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CONDITION.LEVYBYCLASS", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
