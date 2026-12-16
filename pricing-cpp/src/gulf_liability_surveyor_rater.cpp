// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilitySurveyorRater::GulfLiabilitySurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability surveyor");
    }
}

double GulfLiabilitySurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilitySurveyorRater::baseRate(const GulfLiabilitySurveyorInput& in) const {
    const double rate = lookup("GULF_LIABILITY_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfLiabilitySurveyorRater::validate(const GulfLiabilitySurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double GulfLiabilitySurveyorRater::rateBrokerageByAge(const GulfLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SURVEYOR.BROKERAGEBYAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilitySurveyorRater::rateDiscountForPeril(const GulfLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SURVEYOR.DISCOUNTFORPERIL", 1.00);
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

double GulfLiabilitySurveyorRater::rateLevyByAge(const GulfLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SURVEYOR.LEVYBYAGE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilitySurveyorRater::rateLevyByRoute(const GulfLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SURVEYOR.LEVYBYROUTE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilitySurveyorRater::rateCommission(const GulfLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SURVEYOR.COMMISSION", 1.10);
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

double GulfLiabilitySurveyorRater::rateCommissionByRoute(const GulfLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SURVEYOR.COMMISSIONBYROUTE", 0.95);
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

double GulfLiabilitySurveyorRater::rateLoadingForPeril(const GulfLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SURVEYOR.LOADINGFORPERIL", 0.85);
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

}  // namespace qnm::pricing
