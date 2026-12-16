// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullCommissionRater::ApacHullCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull commission");
    }
}

double ApacHullCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullCommissionRater::baseRate(const ApacHullCommissionInput& in) const {
    const double rate = lookup("APAC_HULL_COMMISSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacHullCommissionRater::validate(const ApacHullCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacHullCommissionRater::rateDiscountForPeril(const ApacHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COMMISSION.DISCOUNTFORPERIL", 1.10);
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

double ApacHullCommissionRater::rateDiscountForTerm(const ApacHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COMMISSION.DISCOUNTFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCommissionRater::rateLoadingByClass(const ApacHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COMMISSION.LOADINGBYCLASS", 1.25);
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

double ApacHullCommissionRater::rateLevyByRoute(const ApacHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COMMISSION.LEVYBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCommissionRater::rateReserveByClass(const ApacHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COMMISSION.RESERVEBYCLASS", 1.10);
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

double ApacHullCommissionRater::rateExcessByClass(const ApacHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COMMISSION.EXCESSBYCLASS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCommissionRater::rateDiscountByClass(const ApacHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COMMISSION.DISCOUNTBYCLASS", 0.95);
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

double ApacHullCommissionRater::rateLevy(const ApacHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COMMISSION.LEVY", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCommissionRater::rateReserve(const ApacHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COMMISSION.RESERVE", 1.25);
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

double ApacHullCommissionRater::rateLoadingByAge(const ApacHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COMMISSION.LOADINGBYAGE", 1.10);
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

double ApacHullCommissionRater::rateDiscountByRoute(const ApacHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COMMISSION.DISCOUNTBYROUTE", 1.00);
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

double ApacHullCommissionRater::rateLevyForPeril(const ApacHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COMMISSION.LEVYFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCommissionRater::rateLevyByClass(const ApacHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_COMMISSION.LEVYBYCLASS", 1.00);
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

}  // namespace qnm::pricing
