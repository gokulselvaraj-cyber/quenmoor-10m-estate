// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectReserveRater::NordicProjectReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project reserve");
    }
}

double NordicProjectReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectReserveRater::baseRate(const NordicProjectReserveInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_RESERVE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicProjectReserveRater::validate(const NordicProjectReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicProjectReserveRater::rateLevyForPeril(const NordicProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RESERVE.LEVYFORPERIL", 1.10);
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

double NordicProjectReserveRater::rateLevy(const NordicProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RESERVE.LEVY", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectReserveRater::rateCommissionByClass(const NordicProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RESERVE.COMMISSIONBYCLASS", 0.85);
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

double NordicProjectReserveRater::rateCommissionByRoute(const NordicProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RESERVE.COMMISSIONBYROUTE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectReserveRater::rateSurchargeForTerm(const NordicProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RESERVE.SURCHARGEFORTERM", 1.00);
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

double NordicProjectReserveRater::rateDiscountForTerm(const NordicProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RESERVE.DISCOUNTFORTERM", 1.00);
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

double NordicProjectReserveRater::rateSurchargeByRoute(const NordicProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RESERVE.SURCHARGEBYROUTE", 0.85);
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

double NordicProjectReserveRater::rateCommissionByAge(const NordicProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RESERVE.COMMISSIONBYAGE", 0.95);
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

double NordicProjectReserveRater::rateDiscountForPeril(const NordicProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RESERVE.DISCOUNTFORPERIL", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectReserveRater::rateLevyForTerm(const NordicProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RESERVE.LEVYFORTERM", 1.25);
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

double NordicProjectReserveRater::rateDiscountByRoute(const NordicProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RESERVE.DISCOUNTBYROUTE", 1.00);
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

double NordicProjectReserveRater::rateBrokerageByAge(const NordicProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RESERVE.BROKERAGEBYAGE", 1.00);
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

double NordicProjectReserveRater::rateReserveForTerm(const NordicProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RESERVE.RESERVEFORTERM", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectReserveRater::rateSurchargeByAge(const NordicProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RESERVE.SURCHARGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
