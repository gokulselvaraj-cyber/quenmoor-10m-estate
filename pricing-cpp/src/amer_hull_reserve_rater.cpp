// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullReserveRater::AmerHullReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull reserve");
    }
}

double AmerHullReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullReserveRater::baseRate(const AmerHullReserveInput& in) const {
    const double rate = lookup("AMER_HULL_RESERVE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerHullReserveRater::validate(const AmerHullReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerHullReserveRater::rateReserveByClass(const AmerHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RESERVE.RESERVEBYCLASS", 1.10);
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

double AmerHullReserveRater::rateCommission(const AmerHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RESERVE.COMMISSION", 0.85);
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

double AmerHullReserveRater::rateLevyByRoute(const AmerHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RESERVE.LEVYBYROUTE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullReserveRater::rateExcessByAge(const AmerHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RESERVE.EXCESSBYAGE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullReserveRater::rateBrokerageByAge(const AmerHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RESERVE.BROKERAGEBYAGE", 0.95);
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

double AmerHullReserveRater::rateSurcharge(const AmerHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RESERVE.SURCHARGE", 1.25);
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

double AmerHullReserveRater::rateExcess(const AmerHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RESERVE.EXCESS", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullReserveRater::rateDiscountByClass(const AmerHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RESERVE.DISCOUNTBYCLASS", 0.95);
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

double AmerHullReserveRater::rateExcessByClass(const AmerHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RESERVE.EXCESSBYCLASS", 1.25);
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

double AmerHullReserveRater::rateLoadingForTerm(const AmerHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RESERVE.LOADINGFORTERM", 0.95);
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

double AmerHullReserveRater::rateDiscount(const AmerHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RESERVE.DISCOUNT", 0.85);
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

double AmerHullReserveRater::rateExcessByRoute(const AmerHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RESERVE.EXCESSBYROUTE", 0.95);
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

}  // namespace qnm::pricing
