// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineConditionRater::EmeaMarineConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine condition");
    }
}

double EmeaMarineConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineConditionRater::baseRate(const EmeaMarineConditionInput& in) const {
    const double rate = lookup("EMEA_MARINE_CONDITION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaMarineConditionRater::validate(const EmeaMarineConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaMarineConditionRater::rateReserveByAge(const EmeaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONDITION.RESERVEBYAGE", 1.00);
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

double EmeaMarineConditionRater::rateDiscount(const EmeaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONDITION.DISCOUNT", 1.10);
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

double EmeaMarineConditionRater::rateCommissionForTerm(const EmeaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONDITION.COMMISSIONFORTERM", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineConditionRater::rateSurchargeForPeril(const EmeaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONDITION.SURCHARGEFORPERIL", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineConditionRater::rateCommissionByAge(const EmeaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONDITION.COMMISSIONBYAGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineConditionRater::rateBrokerageForTerm(const EmeaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONDITION.BROKERAGEFORTERM", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineConditionRater::rateLevyByAge(const EmeaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONDITION.LEVYBYAGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineConditionRater::rateLoadingByAge(const EmeaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONDITION.LOADINGBYAGE", 0.95);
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

double EmeaMarineConditionRater::rateExcessByRoute(const EmeaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONDITION.EXCESSBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineConditionRater::rateExcessForTerm(const EmeaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONDITION.EXCESSFORTERM", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineConditionRater::rateSurchargeByRoute(const EmeaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONDITION.SURCHARGEBYROUTE", 1.10);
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

double EmeaMarineConditionRater::rateBrokerageByRoute(const EmeaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONDITION.BROKERAGEBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineConditionRater::rateExcess(const EmeaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CONDITION.EXCESS", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
