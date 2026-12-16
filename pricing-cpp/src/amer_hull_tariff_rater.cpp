// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullTariffRater::AmerHullTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull tariff");
    }
}

double AmerHullTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullTariffRater::baseRate(const AmerHullTariffInput& in) const {
    const double rate = lookup("AMER_HULL_TARIFF.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerHullTariffRater::validate(const AmerHullTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerHullTariffRater::rateExcessByAge(const AmerHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TARIFF.EXCESSBYAGE", 1.00);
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

double AmerHullTariffRater::rateSurchargeForPeril(const AmerHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TARIFF.SURCHARGEFORPERIL", 1.25);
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

double AmerHullTariffRater::rateReserveByAge(const AmerHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TARIFF.RESERVEBYAGE", 1.10);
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

double AmerHullTariffRater::rateDiscountByClass(const AmerHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TARIFF.DISCOUNTBYCLASS", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullTariffRater::rateLoadingByAge(const AmerHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TARIFF.LOADINGBYAGE", 0.85);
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

double AmerHullTariffRater::rateCommissionByRoute(const AmerHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TARIFF.COMMISSIONBYROUTE", 1.10);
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

double AmerHullTariffRater::rateBrokerageByClass(const AmerHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TARIFF.BROKERAGEBYCLASS", 1.10);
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

double AmerHullTariffRater::rateLevyForTerm(const AmerHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TARIFF.LEVYFORTERM", 0.85);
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

double AmerHullTariffRater::rateLoadingForPeril(const AmerHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TARIFF.LOADINGFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullTariffRater::rateLevyByAge(const AmerHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TARIFF.LEVYBYAGE", 1.10);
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

double AmerHullTariffRater::rateLoadingForTerm(const AmerHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TARIFF.LOADINGFORTERM", 0.95);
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

}  // namespace qnm::pricing
