// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerSurveyorRater::EmeaBrokerSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker surveyor");
    }
}

double EmeaBrokerSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerSurveyorRater::baseRate(const EmeaBrokerSurveyorInput& in) const {
    const double rate = lookup("EMEA_BROKER_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaBrokerSurveyorRater::validate(const EmeaBrokerSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaBrokerSurveyorRater::rateCommissionForPeril(const EmeaBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SURVEYOR.COMMISSIONFORPERIL", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSurveyorRater::rateBrokerageForPeril(const EmeaBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SURVEYOR.BROKERAGEFORPERIL", 0.95);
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

double EmeaBrokerSurveyorRater::rateDiscountByAge(const EmeaBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SURVEYOR.DISCOUNTBYAGE", 0.95);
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

double EmeaBrokerSurveyorRater::rateCommissionByRoute(const EmeaBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SURVEYOR.COMMISSIONBYROUTE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSurveyorRater::rateExcessForPeril(const EmeaBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SURVEYOR.EXCESSFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSurveyorRater::rateSurchargeByClass(const EmeaBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SURVEYOR.SURCHARGEBYCLASS", 0.85);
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

double EmeaBrokerSurveyorRater::rateReserve(const EmeaBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SURVEYOR.RESERVE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSurveyorRater::rateSurchargeByAge(const EmeaBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SURVEYOR.SURCHARGEBYAGE", 0.95);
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

double EmeaBrokerSurveyorRater::rateBrokerageByAge(const EmeaBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SURVEYOR.BROKERAGEBYAGE", 1.10);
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

double EmeaBrokerSurveyorRater::rateReserveByRoute(const EmeaBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SURVEYOR.RESERVEBYROUTE", 1.00);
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

double EmeaBrokerSurveyorRater::rateLevyByAge(const EmeaBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SURVEYOR.LEVYBYAGE", 1.00);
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

double EmeaBrokerSurveyorRater::rateBrokerageByRoute(const EmeaBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SURVEYOR.BROKERAGEBYROUTE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
