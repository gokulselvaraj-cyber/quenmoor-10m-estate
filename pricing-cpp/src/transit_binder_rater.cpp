// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitBinderRater::TransitBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit binder");
    }
}

double TransitBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitBinderRater::baseRate(const TransitBinderInput& in) const {
    const double rate = lookup("TRANSIT_BINDER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> TransitBinderRater::validate(const TransitBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double TransitBinderRater::rateLoadingForTerm(const TransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_BINDER.LOADINGFORTERM", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitBinderRater::rateDiscountByRoute(const TransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_BINDER.DISCOUNTBYROUTE", 1.00);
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

double TransitBinderRater::rateLevy(const TransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_BINDER.LEVY", 0.85);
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

double TransitBinderRater::rateDiscountByClass(const TransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_BINDER.DISCOUNTBYCLASS", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitBinderRater::rateLoadingByAge(const TransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_BINDER.LOADINGBYAGE", 1.00);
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

double TransitBinderRater::rateExcessByRoute(const TransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_BINDER.EXCESSBYROUTE", 1.10);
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

double TransitBinderRater::rateSurchargeByAge(const TransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_BINDER.SURCHARGEBYAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitBinderRater::rateDiscountByAge(const TransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_BINDER.DISCOUNTBYAGE", 1.00);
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

double TransitBinderRater::rateDiscount(const TransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_BINDER.DISCOUNT", 1.10);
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

double TransitBinderRater::rateLevyByClass(const TransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_BINDER.LEVYBYCLASS", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitBinderRater::rateReserveForPeril(const TransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_BINDER.RESERVEFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitBinderRater::rateBrokerageByRoute(const TransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_BINDER.BROKERAGEBYROUTE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
