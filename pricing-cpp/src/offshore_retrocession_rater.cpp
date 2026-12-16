// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreRetrocessionRater::OffshoreRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore retrocession");
    }
}

double OffshoreRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreRetrocessionRater::baseRate(const OffshoreRetrocessionInput& in) const {
    const double rate = lookup("OFFSHORE_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> OffshoreRetrocessionRater::validate(const OffshoreRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double OffshoreRetrocessionRater::rateLevyForTerm(const OffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RETROCESSION.LEVYFORTERM", 1.00);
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

double OffshoreRetrocessionRater::rateBrokerageByAge(const OffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RETROCESSION.BROKERAGEBYAGE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRetrocessionRater::rateReserveByClass(const OffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RETROCESSION.RESERVEBYCLASS", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRetrocessionRater::rateLoading(const OffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RETROCESSION.LOADING", 0.85);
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

double OffshoreRetrocessionRater::rateCommissionByRoute(const OffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RETROCESSION.COMMISSIONBYROUTE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRetrocessionRater::rateDiscountByClass(const OffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RETROCESSION.DISCOUNTBYCLASS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRetrocessionRater::rateReserveByAge(const OffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RETROCESSION.RESERVEBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRetrocessionRater::rateBrokerageForTerm(const OffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RETROCESSION.BROKERAGEFORTERM", 1.00);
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

}  // namespace qnm::pricing
