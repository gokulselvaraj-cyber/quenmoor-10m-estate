// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandSurveyorRater::ApacInlandSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland surveyor");
    }
}

double ApacInlandSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandSurveyorRater::baseRate(const ApacInlandSurveyorInput& in) const {
    const double rate = lookup("APAC_INLAND_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacInlandSurveyorRater::validate(const ApacInlandSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacInlandSurveyorRater::rateBrokerageByAge(const ApacInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SURVEYOR.BROKERAGEBYAGE", 1.25);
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

double ApacInlandSurveyorRater::rateExcessForTerm(const ApacInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SURVEYOR.EXCESSFORTERM", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandSurveyorRater::rateSurchargeByRoute(const ApacInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SURVEYOR.SURCHARGEBYROUTE", 1.00);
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

double ApacInlandSurveyorRater::rateReserveForTerm(const ApacInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SURVEYOR.RESERVEFORTERM", 1.10);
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

double ApacInlandSurveyorRater::rateReserveByAge(const ApacInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SURVEYOR.RESERVEBYAGE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandSurveyorRater::rateLoading(const ApacInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SURVEYOR.LOADING", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandSurveyorRater::rateExcessByClass(const ApacInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SURVEYOR.EXCESSBYCLASS", 1.25);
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

double ApacInlandSurveyorRater::rateBrokerageByRoute(const ApacInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SURVEYOR.BROKERAGEBYROUTE", 0.95);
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

double ApacInlandSurveyorRater::rateCommissionByClass(const ApacInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SURVEYOR.COMMISSIONBYCLASS", 1.25);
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

double ApacInlandSurveyorRater::rateSurchargeByAge(const ApacInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SURVEYOR.SURCHARGEBYAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandSurveyorRater::rateBrokerageByClass(const ApacInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SURVEYOR.BROKERAGEBYCLASS", 1.00);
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

double ApacInlandSurveyorRater::rateDiscountByAge(const ApacInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SURVEYOR.DISCOUNTBYAGE", 1.10);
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

}  // namespace qnm::pricing
