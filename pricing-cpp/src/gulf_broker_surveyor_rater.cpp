// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerSurveyorRater::GulfBrokerSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker surveyor");
    }
}

double GulfBrokerSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerSurveyorRater::baseRate(const GulfBrokerSurveyorInput& in) const {
    const double rate = lookup("GULF_BROKER_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfBrokerSurveyorRater::validate(const GulfBrokerSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double GulfBrokerSurveyorRater::rateExcessByClass(const GulfBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SURVEYOR.EXCESSBYCLASS", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerSurveyorRater::rateLevyForTerm(const GulfBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SURVEYOR.LEVYFORTERM", 0.95);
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

double GulfBrokerSurveyorRater::rateDiscountByRoute(const GulfBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SURVEYOR.DISCOUNTBYROUTE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerSurveyorRater::rateSurcharge(const GulfBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SURVEYOR.SURCHARGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerSurveyorRater::rateExcess(const GulfBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SURVEYOR.EXCESS", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerSurveyorRater::rateBrokerageByClass(const GulfBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SURVEYOR.BROKERAGEBYCLASS", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerSurveyorRater::rateSurchargeByClass(const GulfBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SURVEYOR.SURCHARGEBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerSurveyorRater::rateLevyByRoute(const GulfBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SURVEYOR.LEVYBYROUTE", 0.95);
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
