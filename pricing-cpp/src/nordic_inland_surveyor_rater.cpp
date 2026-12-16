// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandSurveyorRater::NordicInlandSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland surveyor");
    }
}

double NordicInlandSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandSurveyorRater::baseRate(const NordicInlandSurveyorInput& in) const {
    const double rate = lookup("NORDIC_INLAND_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicInlandSurveyorRater::validate(const NordicInlandSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double NordicInlandSurveyorRater::rateBrokerageForPeril(const NordicInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SURVEYOR.BROKERAGEFORPERIL", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSurveyorRater::rateLoadingByAge(const NordicInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SURVEYOR.LOADINGBYAGE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSurveyorRater::rateLoadingByClass(const NordicInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SURVEYOR.LOADINGBYCLASS", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSurveyorRater::rateReserveForTerm(const NordicInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SURVEYOR.RESERVEFORTERM", 0.85);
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

double NordicInlandSurveyorRater::rateBrokerage(const NordicInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SURVEYOR.BROKERAGE", 1.10);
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

double NordicInlandSurveyorRater::rateExcess(const NordicInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SURVEYOR.EXCESS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSurveyorRater::rateExcessByClass(const NordicInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SURVEYOR.EXCESSBYCLASS", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSurveyorRater::rateExcessForPeril(const NordicInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SURVEYOR.EXCESSFORPERIL", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
