// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoSurveyorRater::CargoSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo surveyor");
    }
}

double CargoSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoSurveyorRater::baseRate(const CargoSurveyorInput& in) const {
    const double rate = lookup("CARGO_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> CargoSurveyorRater::validate(const CargoSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double CargoSurveyorRater::rateExcessForPeril(const CargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SURVEYOR.EXCESSFORPERIL", 0.95);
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

double CargoSurveyorRater::rateExcessByClass(const CargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SURVEYOR.EXCESSBYCLASS", 0.95);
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

double CargoSurveyorRater::rateDiscountByRoute(const CargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SURVEYOR.DISCOUNTBYROUTE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSurveyorRater::rateSurchargeByClass(const CargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SURVEYOR.SURCHARGEBYCLASS", 1.25);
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

double CargoSurveyorRater::rateExcess(const CargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SURVEYOR.EXCESS", 1.00);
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

double CargoSurveyorRater::rateBrokerageForPeril(const CargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SURVEYOR.BROKERAGEFORPERIL", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSurveyorRater::rateBrokerageByRoute(const CargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SURVEYOR.BROKERAGEBYROUTE", 1.25);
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

double CargoSurveyorRater::rateReserveByClass(const CargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SURVEYOR.RESERVEBYCLASS", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
