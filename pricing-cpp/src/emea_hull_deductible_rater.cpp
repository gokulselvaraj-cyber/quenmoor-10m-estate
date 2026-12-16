// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullDeductibleRater::EmeaHullDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull deductible");
    }
}

double EmeaHullDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullDeductibleRater::baseRate(const EmeaHullDeductibleInput& in) const {
    const double rate = lookup("EMEA_HULL_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaHullDeductibleRater::validate(const EmeaHullDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaHullDeductibleRater::rateLevyByClass(const EmeaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEDUCTIBLE.LEVYBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullDeductibleRater::rateSurchargeByRoute(const EmeaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEDUCTIBLE.SURCHARGEBYROUTE", 1.25);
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

double EmeaHullDeductibleRater::rateDiscountForTerm(const EmeaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEDUCTIBLE.DISCOUNTFORTERM", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullDeductibleRater::rateSurcharge(const EmeaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEDUCTIBLE.SURCHARGE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullDeductibleRater::rateLoadingForTerm(const EmeaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEDUCTIBLE.LOADINGFORTERM", 1.25);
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

double EmeaHullDeductibleRater::rateBrokerageByAge(const EmeaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEDUCTIBLE.BROKERAGEBYAGE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullDeductibleRater::rateSurchargeForTerm(const EmeaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEDUCTIBLE.SURCHARGEFORTERM", 1.00);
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

double EmeaHullDeductibleRater::rateExcessForPeril(const EmeaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEDUCTIBLE.EXCESSFORPERIL", 1.25);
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

double EmeaHullDeductibleRater::rateLevyForTerm(const EmeaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEDUCTIBLE.LEVYFORTERM", 1.00);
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

double EmeaHullDeductibleRater::rateLoadingByRoute(const EmeaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEDUCTIBLE.LOADINGBYROUTE", 0.85);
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

double EmeaHullDeductibleRater::rateBrokerageByRoute(const EmeaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEDUCTIBLE.BROKERAGEBYROUTE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullDeductibleRater::rateReserveForTerm(const EmeaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEDUCTIBLE.RESERVEFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullDeductibleRater::rateReserveForPeril(const EmeaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEDUCTIBLE.RESERVEFORPERIL", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullDeductibleRater::rateLoadingByAge(const EmeaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEDUCTIBLE.LOADINGBYAGE", 1.00);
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
