// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerSurveyorRater::AmerBrokerSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker surveyor");
    }
}

double AmerBrokerSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerSurveyorRater::baseRate(const AmerBrokerSurveyorInput& in) const {
    const double rate = lookup("AMER_BROKER_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerBrokerSurveyorRater::validate(const AmerBrokerSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerBrokerSurveyorRater::rateReserveForPeril(const AmerBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SURVEYOR.RESERVEFORPERIL", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerSurveyorRater::rateSurcharge(const AmerBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SURVEYOR.SURCHARGE", 1.25);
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

double AmerBrokerSurveyorRater::rateDiscountByClass(const AmerBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SURVEYOR.DISCOUNTBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerSurveyorRater::rateCommissionForPeril(const AmerBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SURVEYOR.COMMISSIONFORPERIL", 0.85);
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

double AmerBrokerSurveyorRater::rateLoadingByAge(const AmerBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SURVEYOR.LOADINGBYAGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
