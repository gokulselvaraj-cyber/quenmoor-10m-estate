// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineSurveyorRater::NordicMarineSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine surveyor");
    }
}

double NordicMarineSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineSurveyorRater::baseRate(const NordicMarineSurveyorInput& in) const {
    const double rate = lookup("NORDIC_MARINE_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicMarineSurveyorRater::validate(const NordicMarineSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicMarineSurveyorRater::rateBrokerageByAge(const NordicMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SURVEYOR.BROKERAGEBYAGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSurveyorRater::rateExcessByAge(const NordicMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SURVEYOR.EXCESSBYAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSurveyorRater::rateDiscountByAge(const NordicMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SURVEYOR.DISCOUNTBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSurveyorRater::rateReserveByAge(const NordicMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SURVEYOR.RESERVEBYAGE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSurveyorRater::rateReserve(const NordicMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SURVEYOR.RESERVE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSurveyorRater::rateSurchargeByClass(const NordicMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SURVEYOR.SURCHARGEBYCLASS", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSurveyorRater::rateLoadingForPeril(const NordicMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SURVEYOR.LOADINGFORPERIL", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSurveyorRater::rateLevyByAge(const NordicMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SURVEYOR.LEVYBYAGE", 1.00);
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

double NordicMarineSurveyorRater::rateSurchargeForTerm(const NordicMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SURVEYOR.SURCHARGEFORTERM", 1.10);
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

double NordicMarineSurveyorRater::rateLoading(const NordicMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SURVEYOR.LOADING", 1.10);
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
