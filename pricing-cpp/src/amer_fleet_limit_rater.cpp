// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetLimitRater::AmerFleetLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet limit");
    }
}

double AmerFleetLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetLimitRater::baseRate(const AmerFleetLimitInput& in) const {
    const double rate = lookup("AMER_FLEET_LIMIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerFleetLimitRater::validate(const AmerFleetLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerFleetLimitRater::rateReserveForPeril(const AmerFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LIMIT.RESERVEFORPERIL", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetLimitRater::rateBrokerageForPeril(const AmerFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LIMIT.BROKERAGEFORPERIL", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetLimitRater::rateExcessByRoute(const AmerFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LIMIT.EXCESSBYROUTE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetLimitRater::rateDiscountForTerm(const AmerFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LIMIT.DISCOUNTFORTERM", 0.85);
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

double AmerFleetLimitRater::rateExcessByClass(const AmerFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LIMIT.EXCESSBYCLASS", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetLimitRater::rateDiscountByAge(const AmerFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LIMIT.DISCOUNTBYAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetLimitRater::rateBrokerageByAge(const AmerFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LIMIT.BROKERAGEBYAGE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetLimitRater::rateLoadingForPeril(const AmerFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LIMIT.LOADINGFORPERIL", 1.10);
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

double AmerFleetLimitRater::rateCommissionForTerm(const AmerFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LIMIT.COMMISSIONFORTERM", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetLimitRater::rateDiscount(const AmerFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LIMIT.DISCOUNT", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetLimitRater::rateLevyByRoute(const AmerFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LIMIT.LEVYBYROUTE", 1.00);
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

double AmerFleetLimitRater::rateBrokerageByClass(const AmerFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_LIMIT.BROKERAGEBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
