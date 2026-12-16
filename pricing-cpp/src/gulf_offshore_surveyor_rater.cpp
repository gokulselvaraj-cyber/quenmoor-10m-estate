// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreSurveyorRater::GulfOffshoreSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore surveyor");
    }
}

double GulfOffshoreSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreSurveyorRater::baseRate(const GulfOffshoreSurveyorInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_SURVEYOR.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfOffshoreSurveyorRater::validate(const GulfOffshoreSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfOffshoreSurveyorRater::rateSurchargeByAge(const GulfOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SURVEYOR.SURCHARGEBYAGE", 1.10);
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

double GulfOffshoreSurveyorRater::rateReserveByClass(const GulfOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SURVEYOR.RESERVEBYCLASS", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreSurveyorRater::rateLoadingForPeril(const GulfOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SURVEYOR.LOADINGFORPERIL", 1.25);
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

double GulfOffshoreSurveyorRater::rateDiscountByAge(const GulfOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SURVEYOR.DISCOUNTBYAGE", 0.95);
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

double GulfOffshoreSurveyorRater::rateBrokerageByClass(const GulfOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SURVEYOR.BROKERAGEBYCLASS", 1.25);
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

double GulfOffshoreSurveyorRater::rateSurchargeForPeril(const GulfOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SURVEYOR.SURCHARGEFORPERIL", 0.85);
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

double GulfOffshoreSurveyorRater::rateLevyByClass(const GulfOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SURVEYOR.LEVYBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreSurveyorRater::rateDiscountForPeril(const GulfOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SURVEYOR.DISCOUNTFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
