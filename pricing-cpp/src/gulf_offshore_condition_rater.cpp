// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreConditionRater::GulfOffshoreConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore condition");
    }
}

double GulfOffshoreConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreConditionRater::baseRate(const GulfOffshoreConditionInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_CONDITION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfOffshoreConditionRater::validate(const GulfOffshoreConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double GulfOffshoreConditionRater::rateExcess(const GulfOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONDITION.EXCESS", 1.10);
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

double GulfOffshoreConditionRater::rateBrokerageByAge(const GulfOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONDITION.BROKERAGEBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreConditionRater::rateDiscountForTerm(const GulfOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONDITION.DISCOUNTFORTERM", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreConditionRater::rateLoadingForTerm(const GulfOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONDITION.LOADINGFORTERM", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreConditionRater::rateExcessByAge(const GulfOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONDITION.EXCESSBYAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreConditionRater::rateSurchargeForTerm(const GulfOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONDITION.SURCHARGEFORTERM", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreConditionRater::rateReserveByAge(const GulfOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONDITION.RESERVEBYAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreConditionRater::rateCommission(const GulfOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONDITION.COMMISSION", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreConditionRater::rateSurchargeByClass(const GulfOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONDITION.SURCHARGEBYCLASS", 1.25);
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

double GulfOffshoreConditionRater::rateReserveByRoute(const GulfOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONDITION.RESERVEBYROUTE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreConditionRater::rateLevyForTerm(const GulfOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONDITION.LEVYFORTERM", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
