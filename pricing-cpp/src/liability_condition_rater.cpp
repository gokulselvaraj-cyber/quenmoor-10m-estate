// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityConditionRater::LiabilityConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability condition");
    }
}

double LiabilityConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityConditionRater::baseRate(const LiabilityConditionInput& in) const {
    const double rate = lookup("LIABILITY_CONDITION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> LiabilityConditionRater::validate(const LiabilityConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double LiabilityConditionRater::rateReserveByAge(const LiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONDITION.RESERVEBYAGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityConditionRater::rateBrokerageByAge(const LiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONDITION.BROKERAGEBYAGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityConditionRater::rateSurchargeByClass(const LiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONDITION.SURCHARGEBYCLASS", 1.25);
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

double LiabilityConditionRater::rateSurcharge(const LiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONDITION.SURCHARGE", 0.85);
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

double LiabilityConditionRater::rateCommission(const LiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONDITION.COMMISSION", 0.95);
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

double LiabilityConditionRater::rateLoadingForTerm(const LiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONDITION.LOADINGFORTERM", 1.00);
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

double LiabilityConditionRater::rateDiscountByAge(const LiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONDITION.DISCOUNTBYAGE", 0.85);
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

double LiabilityConditionRater::rateExcessForTerm(const LiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONDITION.EXCESSFORTERM", 1.25);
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

double LiabilityConditionRater::rateLoadingByRoute(const LiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONDITION.LOADINGBYROUTE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityConditionRater::rateCommissionByClass(const LiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONDITION.COMMISSIONBYCLASS", 1.00);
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

double LiabilityConditionRater::rateLevyByClass(const LiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONDITION.LEVYBYCLASS", 0.95);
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

double LiabilityConditionRater::rateSurchargeByRoute(const LiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONDITION.SURCHARGEBYROUTE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityConditionRater::rateSurchargeForPeril(const LiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONDITION.SURCHARGEFORPERIL", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityConditionRater::rateLoadingByClass(const LiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONDITION.LOADINGBYCLASS", 0.85);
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

}  // namespace qnm::pricing
