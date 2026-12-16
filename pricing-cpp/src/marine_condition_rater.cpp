// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineConditionRater::MarineConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine condition");
    }
}

double MarineConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineConditionRater::baseRate(const MarineConditionInput& in) const {
    const double rate = lookup("MARINE_CONDITION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> MarineConditionRater::validate(const MarineConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double MarineConditionRater::rateBrokerage(const MarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CONDITION.BROKERAGE", 1.25);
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

double MarineConditionRater::rateLevyForTerm(const MarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CONDITION.LEVYFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineConditionRater::rateBrokerageForPeril(const MarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CONDITION.BROKERAGEFORPERIL", 0.95);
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

double MarineConditionRater::rateReserveForPeril(const MarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CONDITION.RESERVEFORPERIL", 0.95);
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

double MarineConditionRater::rateDiscountByAge(const MarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CONDITION.DISCOUNTBYAGE", 1.25);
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

double MarineConditionRater::rateSurcharge(const MarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CONDITION.SURCHARGE", 1.10);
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

double MarineConditionRater::rateReserve(const MarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CONDITION.RESERVE", 1.10);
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

double MarineConditionRater::rateExcessByClass(const MarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CONDITION.EXCESSBYCLASS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineConditionRater::rateLevyForPeril(const MarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CONDITION.LEVYFORPERIL", 0.95);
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

}  // namespace qnm::pricing
