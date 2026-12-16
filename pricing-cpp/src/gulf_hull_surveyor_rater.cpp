// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullSurveyorRater::GulfHullSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull surveyor");
    }
}

double GulfHullSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullSurveyorRater::baseRate(const GulfHullSurveyorInput& in) const {
    const double rate = lookup("GULF_HULL_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfHullSurveyorRater::validate(const GulfHullSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double GulfHullSurveyorRater::rateCommission(const GulfHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SURVEYOR.COMMISSION", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullSurveyorRater::rateExcessByClass(const GulfHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SURVEYOR.EXCESSBYCLASS", 1.00);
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

double GulfHullSurveyorRater::rateLevyByClass(const GulfHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SURVEYOR.LEVYBYCLASS", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullSurveyorRater::rateSurchargeByAge(const GulfHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SURVEYOR.SURCHARGEBYAGE", 1.25);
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

double GulfHullSurveyorRater::rateDiscountForPeril(const GulfHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SURVEYOR.DISCOUNTFORPERIL", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullSurveyorRater::rateLevy(const GulfHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SURVEYOR.LEVY", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullSurveyorRater::rateSurcharge(const GulfHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SURVEYOR.SURCHARGE", 0.85);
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

double GulfHullSurveyorRater::rateDiscountByRoute(const GulfHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SURVEYOR.DISCOUNTBYROUTE", 0.95);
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

double GulfHullSurveyorRater::rateLevyForPeril(const GulfHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SURVEYOR.LEVYFORPERIL", 1.25);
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

double GulfHullSurveyorRater::rateCommissionByRoute(const GulfHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SURVEYOR.COMMISSIONBYROUTE", 1.25);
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

double GulfHullSurveyorRater::rateDiscount(const GulfHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_SURVEYOR.DISCOUNT", 1.00);
    if (in.gross_amount > 50000) {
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
