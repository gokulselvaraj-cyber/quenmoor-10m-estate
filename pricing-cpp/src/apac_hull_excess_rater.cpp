// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullExcessRater::ApacHullExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull excess");
    }
}

double ApacHullExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullExcessRater::baseRate(const ApacHullExcessInput& in) const {
    const double rate = lookup("APAC_HULL_EXCESS.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacHullExcessRater::validate(const ApacHullExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacHullExcessRater::rateDiscount(const ApacHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCESS.DISCOUNT", 0.95);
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

double ApacHullExcessRater::rateLoadingForPeril(const ApacHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCESS.LOADINGFORPERIL", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullExcessRater::rateSurchargeForTerm(const ApacHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCESS.SURCHARGEFORTERM", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullExcessRater::rateLevy(const ApacHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCESS.LEVY", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullExcessRater::rateReserveByRoute(const ApacHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCESS.RESERVEBYROUTE", 1.00);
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

double ApacHullExcessRater::rateLoading(const ApacHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCESS.LOADING", 1.25);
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

double ApacHullExcessRater::rateDiscountForPeril(const ApacHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCESS.DISCOUNTFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullExcessRater::rateBrokerageForPeril(const ApacHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCESS.BROKERAGEFORPERIL", 1.00);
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

double ApacHullExcessRater::rateLevyForPeril(const ApacHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCESS.LEVYFORPERIL", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullExcessRater::rateLevyForTerm(const ApacHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCESS.LEVYFORTERM", 1.25);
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

double ApacHullExcessRater::rateLevyByClass(const ApacHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCESS.LEVYBYCLASS", 1.25);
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

double ApacHullExcessRater::rateCommissionByClass(const ApacHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCESS.COMMISSIONBYCLASS", 1.10);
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

double ApacHullExcessRater::rateReserveByClass(const ApacHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCESS.RESERVEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
