// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineSurveyorRater::MarineSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine surveyor");
    }
}

double MarineSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineSurveyorRater::baseRate(const MarineSurveyorInput& in) const {
    const double rate = lookup("MARINE_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> MarineSurveyorRater::validate(const MarineSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double MarineSurveyorRater::rateLevyForPeril(const MarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SURVEYOR.LEVYFORPERIL", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineSurveyorRater::rateSurchargeByClass(const MarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SURVEYOR.SURCHARGEBYCLASS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineSurveyorRater::rateReserveByRoute(const MarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SURVEYOR.RESERVEBYROUTE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineSurveyorRater::rateBrokerageByRoute(const MarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SURVEYOR.BROKERAGEBYROUTE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineSurveyorRater::rateCommissionByAge(const MarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SURVEYOR.COMMISSIONBYAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineSurveyorRater::rateExcess(const MarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SURVEYOR.EXCESS", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineSurveyorRater::rateLevy(const MarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SURVEYOR.LEVY", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineSurveyorRater::rateSurchargeByAge(const MarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SURVEYOR.SURCHARGEBYAGE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineSurveyorRater::rateDiscount(const MarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SURVEYOR.DISCOUNT", 1.25);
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

double MarineSurveyorRater::rateReserveForTerm(const MarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SURVEYOR.RESERVEFORTERM", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineSurveyorRater::rateSurchargeByRoute(const MarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SURVEYOR.SURCHARGEBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineSurveyorRater::rateBrokerageForPeril(const MarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SURVEYOR.BROKERAGEFORPERIL", 0.85);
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

double MarineSurveyorRater::rateCommission(const MarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SURVEYOR.COMMISSION", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
