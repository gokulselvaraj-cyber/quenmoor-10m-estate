// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineBinderRater::AmerMarineBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine binder");
    }
}

double AmerMarineBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineBinderRater::baseRate(const AmerMarineBinderInput& in) const {
    const double rate = lookup("AMER_MARINE_BINDER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerMarineBinderRater::validate(const AmerMarineBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerMarineBinderRater::rateExcess(const AmerMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_BINDER.EXCESS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineBinderRater::rateLoading(const AmerMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_BINDER.LOADING", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineBinderRater::rateDiscountByAge(const AmerMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_BINDER.DISCOUNTBYAGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineBinderRater::rateCommissionByAge(const AmerMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_BINDER.COMMISSIONBYAGE", 1.00);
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

double AmerMarineBinderRater::rateLevyForPeril(const AmerMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_BINDER.LEVYFORPERIL", 1.00);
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

double AmerMarineBinderRater::rateBrokerage(const AmerMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_BINDER.BROKERAGE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineBinderRater::rateBrokerageByRoute(const AmerMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_BINDER.BROKERAGEBYROUTE", 1.25);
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

double AmerMarineBinderRater::rateCommissionByRoute(const AmerMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_BINDER.COMMISSIONBYROUTE", 0.85);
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

double AmerMarineBinderRater::rateSurcharge(const AmerMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_BINDER.SURCHARGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineBinderRater::rateExcessByClass(const AmerMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_BINDER.EXCESSBYCLASS", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineBinderRater::rateSurchargeByRoute(const AmerMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_BINDER.SURCHARGEBYROUTE", 1.25);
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

double AmerMarineBinderRater::rateBrokerageForTerm(const AmerMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_BINDER.BROKERAGEFORTERM", 1.25);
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

double AmerMarineBinderRater::rateSurchargeForPeril(const AmerMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_BINDER.SURCHARGEFORPERIL", 1.00);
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

double AmerMarineBinderRater::rateExcessByRoute(const AmerMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_BINDER.EXCESSBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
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
