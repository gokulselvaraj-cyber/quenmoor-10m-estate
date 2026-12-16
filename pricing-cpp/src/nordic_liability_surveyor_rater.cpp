// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilitySurveyorRater::NordicLiabilitySurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability surveyor");
    }
}

double NordicLiabilitySurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilitySurveyorRater::baseRate(const NordicLiabilitySurveyorInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicLiabilitySurveyorRater::validate(const NordicLiabilitySurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicLiabilitySurveyorRater::rateLoadingByAge(const NordicLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SURVEYOR.LOADINGBYAGE", 1.00);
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

double NordicLiabilitySurveyorRater::rateCommissionForTerm(const NordicLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SURVEYOR.COMMISSIONFORTERM", 1.00);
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

double NordicLiabilitySurveyorRater::rateLoading(const NordicLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SURVEYOR.LOADING", 1.00);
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

double NordicLiabilitySurveyorRater::rateDiscountForPeril(const NordicLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SURVEYOR.DISCOUNTFORPERIL", 0.85);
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

double NordicLiabilitySurveyorRater::rateDiscountByRoute(const NordicLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SURVEYOR.DISCOUNTBYROUTE", 1.00);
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

double NordicLiabilitySurveyorRater::rateSurchargeByClass(const NordicLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SURVEYOR.SURCHARGEBYCLASS", 1.00);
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

double NordicLiabilitySurveyorRater::rateBrokerageByRoute(const NordicLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SURVEYOR.BROKERAGEBYROUTE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySurveyorRater::rateLevyByClass(const NordicLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SURVEYOR.LEVYBYCLASS", 1.10);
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

double NordicLiabilitySurveyorRater::rateSurcharge(const NordicLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SURVEYOR.SURCHARGE", 0.85);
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

double NordicLiabilitySurveyorRater::rateReserveByRoute(const NordicLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SURVEYOR.RESERVEBYROUTE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
