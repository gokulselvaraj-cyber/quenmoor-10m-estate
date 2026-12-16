// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullCoverageRater::NordicHullCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull coverage");
    }
}

double NordicHullCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullCoverageRater::baseRate(const NordicHullCoverageInput& in) const {
    const double rate = lookup("NORDIC_HULL_COVERAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicHullCoverageRater::validate(const NordicHullCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicHullCoverageRater::rateDiscountByClass(const NordicHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COVERAGE.DISCOUNTBYCLASS", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCoverageRater::rateCommissionByAge(const NordicHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COVERAGE.COMMISSIONBYAGE", 1.25);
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

double NordicHullCoverageRater::rateDiscountForTerm(const NordicHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COVERAGE.DISCOUNTFORTERM", 1.25);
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

double NordicHullCoverageRater::rateReserveForPeril(const NordicHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COVERAGE.RESERVEFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCoverageRater::rateReserveByAge(const NordicHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COVERAGE.RESERVEBYAGE", 1.00);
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

double NordicHullCoverageRater::rateCommissionByRoute(const NordicHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COVERAGE.COMMISSIONBYROUTE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCoverageRater::rateLevyForTerm(const NordicHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COVERAGE.LEVYFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCoverageRater::rateBrokerageByClass(const NordicHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COVERAGE.BROKERAGEBYCLASS", 1.10);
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

double NordicHullCoverageRater::rateSurchargeByRoute(const NordicHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COVERAGE.SURCHARGEBYROUTE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCoverageRater::rateReserve(const NordicHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COVERAGE.RESERVE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCoverageRater::rateCommissionByClass(const NordicHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COVERAGE.COMMISSIONBYCLASS", 1.00);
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

double NordicHullCoverageRater::rateBrokerageByAge(const NordicHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COVERAGE.BROKERAGEBYAGE", 1.25);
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

double NordicHullCoverageRater::rateDiscountByAge(const NordicHullCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COVERAGE.DISCOUNTBYAGE", 1.25);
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

}  // namespace qnm::pricing
