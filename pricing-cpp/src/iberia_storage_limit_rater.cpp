// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageLimitRater::IberiaStorageLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage limit");
    }
}

double IberiaStorageLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageLimitRater::baseRate(const IberiaStorageLimitInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_LIMIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaStorageLimitRater::validate(const IberiaStorageLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double IberiaStorageLimitRater::rateBrokerage(const IberiaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LIMIT.BROKERAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLimitRater::rateDiscountForPeril(const IberiaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LIMIT.DISCOUNTFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLimitRater::rateReserve(const IberiaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LIMIT.RESERVE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLimitRater::rateSurchargeByRoute(const IberiaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LIMIT.SURCHARGEBYROUTE", 0.85);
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

double IberiaStorageLimitRater::rateExcessByAge(const IberiaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LIMIT.EXCESSBYAGE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLimitRater::rateCommissionByAge(const IberiaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LIMIT.COMMISSIONBYAGE", 1.00);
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

double IberiaStorageLimitRater::rateBrokerageByAge(const IberiaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LIMIT.BROKERAGEBYAGE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLimitRater::rateCommissionForTerm(const IberiaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LIMIT.COMMISSIONFORTERM", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLimitRater::rateExcess(const IberiaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LIMIT.EXCESS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLimitRater::rateDiscountForTerm(const IberiaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LIMIT.DISCOUNTFORTERM", 1.25);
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

double IberiaStorageLimitRater::rateLevy(const IberiaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LIMIT.LEVY", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
