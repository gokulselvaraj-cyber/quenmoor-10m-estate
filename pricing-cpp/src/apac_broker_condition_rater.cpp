// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerConditionRater::ApacBrokerConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker condition");
    }
}

double ApacBrokerConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerConditionRater::baseRate(const ApacBrokerConditionInput& in) const {
    const double rate = lookup("APAC_BROKER_CONDITION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacBrokerConditionRater::validate(const ApacBrokerConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacBrokerConditionRater::rateDiscount(const ApacBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONDITION.DISCOUNT", 0.85);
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

double ApacBrokerConditionRater::rateLoadingByClass(const ApacBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONDITION.LOADINGBYCLASS", 1.10);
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

double ApacBrokerConditionRater::rateExcessByClass(const ApacBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONDITION.EXCESSBYCLASS", 0.85);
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

double ApacBrokerConditionRater::rateBrokerageForTerm(const ApacBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONDITION.BROKERAGEFORTERM", 0.95);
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

double ApacBrokerConditionRater::rateLevyByRoute(const ApacBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONDITION.LEVYBYROUTE", 1.25);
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

double ApacBrokerConditionRater::rateExcessByRoute(const ApacBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONDITION.EXCESSBYROUTE", 0.95);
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

double ApacBrokerConditionRater::rateSurchargeByAge(const ApacBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONDITION.SURCHARGEBYAGE", 0.85);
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

double ApacBrokerConditionRater::rateReserveByRoute(const ApacBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONDITION.RESERVEBYROUTE", 1.00);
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

}  // namespace qnm::pricing
