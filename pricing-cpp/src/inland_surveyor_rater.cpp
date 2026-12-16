// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandSurveyorRater::InlandSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland surveyor");
    }
}

double InlandSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandSurveyorRater::baseRate(const InlandSurveyorInput& in) const {
    const double rate = lookup("INLAND_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> InlandSurveyorRater::validate(const InlandSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double InlandSurveyorRater::rateLoadingForPeril(const InlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SURVEYOR.LOADINGFORPERIL", 1.10);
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

double InlandSurveyorRater::rateLoadingByClass(const InlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SURVEYOR.LOADINGBYCLASS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandSurveyorRater::rateDiscountForPeril(const InlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SURVEYOR.DISCOUNTFORPERIL", 1.10);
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

double InlandSurveyorRater::rateBrokerageByAge(const InlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SURVEYOR.BROKERAGEBYAGE", 1.25);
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

double InlandSurveyorRater::rateSurchargeByAge(const InlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SURVEYOR.SURCHARGEBYAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandSurveyorRater::rateSurcharge(const InlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SURVEYOR.SURCHARGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandSurveyorRater::rateSurchargeByRoute(const InlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SURVEYOR.SURCHARGEBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandSurveyorRater::rateBrokerageByClass(const InlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SURVEYOR.BROKERAGEBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandSurveyorRater::rateReserveForTerm(const InlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SURVEYOR.RESERVEFORTERM", 0.85);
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

double InlandSurveyorRater::rateExcessByAge(const InlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SURVEYOR.EXCESSBYAGE", 0.85);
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

double InlandSurveyorRater::rateReserveByAge(const InlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SURVEYOR.RESERVEBYAGE", 1.00);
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

double InlandSurveyorRater::rateExcessForPeril(const InlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SURVEYOR.EXCESSFORPERIL", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandSurveyorRater::rateReserve(const InlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SURVEYOR.RESERVE", 1.00);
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

double InlandSurveyorRater::rateReserveByClass(const InlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SURVEYOR.RESERVEBYCLASS", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
