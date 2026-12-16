// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandSurveyorRater::AmerInlandSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland surveyor");
    }
}

double AmerInlandSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandSurveyorRater::baseRate(const AmerInlandSurveyorInput& in) const {
    const double rate = lookup("AMER_INLAND_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerInlandSurveyorRater::validate(const AmerInlandSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerInlandSurveyorRater::rateSurchargeByAge(const AmerInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SURVEYOR.SURCHARGEBYAGE", 1.10);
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

double AmerInlandSurveyorRater::rateLevy(const AmerInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SURVEYOR.LEVY", 0.85);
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

double AmerInlandSurveyorRater::rateSurchargeByRoute(const AmerInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SURVEYOR.SURCHARGEBYROUTE", 1.00);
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

double AmerInlandSurveyorRater::rateDiscount(const AmerInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SURVEYOR.DISCOUNT", 1.00);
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

double AmerInlandSurveyorRater::rateReserveByClass(const AmerInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SURVEYOR.RESERVEBYCLASS", 1.10);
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

double AmerInlandSurveyorRater::rateReserve(const AmerInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SURVEYOR.RESERVE", 1.25);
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

double AmerInlandSurveyorRater::rateSurchargeForPeril(const AmerInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SURVEYOR.SURCHARGEFORPERIL", 0.85);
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

double AmerInlandSurveyorRater::rateLevyForTerm(const AmerInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SURVEYOR.LEVYFORTERM", 0.85);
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

double AmerInlandSurveyorRater::rateDiscountForTerm(const AmerInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SURVEYOR.DISCOUNTFORTERM", 1.00);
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

double AmerInlandSurveyorRater::rateExcessForTerm(const AmerInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SURVEYOR.EXCESSFORTERM", 1.00);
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

double AmerInlandSurveyorRater::rateCommissionForTerm(const AmerInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SURVEYOR.COMMISSIONFORTERM", 1.25);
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

double AmerInlandSurveyorRater::rateExcess(const AmerInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SURVEYOR.EXCESS", 0.95);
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

double AmerInlandSurveyorRater::rateDiscountForPeril(const AmerInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SURVEYOR.DISCOUNTFORPERIL", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
