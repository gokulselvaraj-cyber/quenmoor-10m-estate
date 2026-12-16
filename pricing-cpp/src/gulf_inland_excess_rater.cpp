// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandExcessRater::GulfInlandExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland excess");
    }
}

double GulfInlandExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandExcessRater::baseRate(const GulfInlandExcessInput& in) const {
    const double rate = lookup("GULF_INLAND_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfInlandExcessRater::validate(const GulfInlandExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double GulfInlandExcessRater::rateDiscountForTerm(const GulfInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCESS.DISCOUNTFORTERM", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandExcessRater::rateLoadingForTerm(const GulfInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCESS.LOADINGFORTERM", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandExcessRater::rateLevyForPeril(const GulfInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCESS.LEVYFORPERIL", 1.00);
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

double GulfInlandExcessRater::rateDiscountForPeril(const GulfInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCESS.DISCOUNTFORPERIL", 1.25);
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

double GulfInlandExcessRater::rateReserveForPeril(const GulfInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCESS.RESERVEFORPERIL", 0.95);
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

double GulfInlandExcessRater::rateLevyByClass(const GulfInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCESS.LEVYBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandExcessRater::rateLevyForTerm(const GulfInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCESS.LEVYFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandExcessRater::rateCommissionByClass(const GulfInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCESS.COMMISSIONBYCLASS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandExcessRater::rateBrokerageByClass(const GulfInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCESS.BROKERAGEBYCLASS", 0.85);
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

double GulfInlandExcessRater::rateLoadingByClass(const GulfInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCESS.LOADINGBYCLASS", 1.25);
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

double GulfInlandExcessRater::rateReserveByClass(const GulfInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCESS.RESERVEBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandExcessRater::rateCommissionByRoute(const GulfInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCESS.COMMISSIONBYROUTE", 0.95);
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

}  // namespace qnm::pricing
