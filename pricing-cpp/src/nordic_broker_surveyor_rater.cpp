// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerSurveyorRater::NordicBrokerSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker surveyor");
    }
}

double NordicBrokerSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerSurveyorRater::baseRate(const NordicBrokerSurveyorInput& in) const {
    const double rate = lookup("NORDIC_BROKER_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicBrokerSurveyorRater::validate(const NordicBrokerSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double NordicBrokerSurveyorRater::rateReserveByRoute(const NordicBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SURVEYOR.RESERVEBYROUTE", 0.85);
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

double NordicBrokerSurveyorRater::rateLoadingByClass(const NordicBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SURVEYOR.LOADINGBYCLASS", 0.85);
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

double NordicBrokerSurveyorRater::rateDiscountForPeril(const NordicBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SURVEYOR.DISCOUNTFORPERIL", 1.10);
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

double NordicBrokerSurveyorRater::rateReserveByClass(const NordicBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SURVEYOR.RESERVEBYCLASS", 1.10);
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

double NordicBrokerSurveyorRater::rateReserveForTerm(const NordicBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SURVEYOR.RESERVEFORTERM", 0.95);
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

double NordicBrokerSurveyorRater::rateLevyByRoute(const NordicBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SURVEYOR.LEVYBYROUTE", 0.95);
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

double NordicBrokerSurveyorRater::rateLevyForTerm(const NordicBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SURVEYOR.LEVYFORTERM", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerSurveyorRater::rateSurchargeByAge(const NordicBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SURVEYOR.SURCHARGEBYAGE", 1.10);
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

double NordicBrokerSurveyorRater::rateLevy(const NordicBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SURVEYOR.LEVY", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerSurveyorRater::rateBrokerage(const NordicBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SURVEYOR.BROKERAGE", 0.85);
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

}  // namespace qnm::pricing
