// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectLineslipRater::AmerProjectLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project lineslip");
    }
}

double AmerProjectLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectLineslipRater::baseRate(const AmerProjectLineslipInput& in) const {
    const double rate = lookup("AMER_PROJECT_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerProjectLineslipRater::validate(const AmerProjectLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerProjectLineslipRater::rateReserveForPeril(const AmerProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LINESLIP.RESERVEFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLineslipRater::rateCommissionByRoute(const AmerProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LINESLIP.COMMISSIONBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLineslipRater::rateBrokerage(const AmerProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LINESLIP.BROKERAGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLineslipRater::rateDiscountForPeril(const AmerProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LINESLIP.DISCOUNTFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLineslipRater::rateCommissionForPeril(const AmerProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LINESLIP.COMMISSIONFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLineslipRater::rateSurchargeByRoute(const AmerProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LINESLIP.SURCHARGEBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLineslipRater::rateSurchargeForTerm(const AmerProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LINESLIP.SURCHARGEFORTERM", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLineslipRater::rateLevyByAge(const AmerProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LINESLIP.LEVYBYAGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLineslipRater::rateLevyForPeril(const AmerProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LINESLIP.LEVYFORPERIL", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLineslipRater::rateExcessByClass(const AmerProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LINESLIP.EXCESSBYCLASS", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLineslipRater::rateExcessByAge(const AmerProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LINESLIP.EXCESSBYAGE", 1.00);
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

}  // namespace qnm::pricing
