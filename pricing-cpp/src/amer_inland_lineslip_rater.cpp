// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandLineslipRater::AmerInlandLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland lineslip");
    }
}

double AmerInlandLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandLineslipRater::baseRate(const AmerInlandLineslipInput& in) const {
    const double rate = lookup("AMER_INLAND_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerInlandLineslipRater::validate(const AmerInlandLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double AmerInlandLineslipRater::rateBrokerageByRoute(const AmerInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_LINESLIP.BROKERAGEBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandLineslipRater::rateBrokerageForPeril(const AmerInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_LINESLIP.BROKERAGEFORPERIL", 1.25);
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

double AmerInlandLineslipRater::rateCommissionByRoute(const AmerInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_LINESLIP.COMMISSIONBYROUTE", 1.10);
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

double AmerInlandLineslipRater::rateExcess(const AmerInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_LINESLIP.EXCESS", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandLineslipRater::rateDiscountByAge(const AmerInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_LINESLIP.DISCOUNTBYAGE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandLineslipRater::rateReserveByRoute(const AmerInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_LINESLIP.RESERVEBYROUTE", 1.25);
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

double AmerInlandLineslipRater::rateDiscountForPeril(const AmerInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_LINESLIP.DISCOUNTFORPERIL", 0.85);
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

double AmerInlandLineslipRater::rateSurchargeByAge(const AmerInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_LINESLIP.SURCHARGEBYAGE", 1.10);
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

double AmerInlandLineslipRater::rateDiscountByClass(const AmerInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_LINESLIP.DISCOUNTBYCLASS", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandLineslipRater::rateLevyByClass(const AmerInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_LINESLIP.LEVYBYCLASS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandLineslipRater::rateSurchargeForPeril(const AmerInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_LINESLIP.SURCHARGEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
