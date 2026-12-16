// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullSurveyorRater::NordicHullSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull surveyor");
    }
}

double NordicHullSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullSurveyorRater::baseRate(const NordicHullSurveyorInput& in) const {
    const double rate = lookup("NORDIC_HULL_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicHullSurveyorRater::validate(const NordicHullSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicHullSurveyorRater::rateSurchargeByRoute(const NordicHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SURVEYOR.SURCHARGEBYROUTE", 0.95);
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

double NordicHullSurveyorRater::rateExcessForPeril(const NordicHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SURVEYOR.EXCESSFORPERIL", 1.00);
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

double NordicHullSurveyorRater::rateLevy(const NordicHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SURVEYOR.LEVY", 1.25);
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

double NordicHullSurveyorRater::rateLoadingForPeril(const NordicHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SURVEYOR.LOADINGFORPERIL", 0.85);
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

double NordicHullSurveyorRater::rateReserveByRoute(const NordicHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SURVEYOR.RESERVEBYROUTE", 1.25);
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

double NordicHullSurveyorRater::rateExcessByClass(const NordicHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SURVEYOR.EXCESSBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullSurveyorRater::rateDiscountForTerm(const NordicHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SURVEYOR.DISCOUNTFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullSurveyorRater::rateBrokerage(const NordicHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SURVEYOR.BROKERAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullSurveyorRater::rateReserveByAge(const NordicHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SURVEYOR.RESERVEBYAGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullSurveyorRater::rateCommissionByAge(const NordicHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SURVEYOR.COMMISSIONBYAGE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullSurveyorRater::rateSurchargeByClass(const NordicHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SURVEYOR.SURCHARGEBYCLASS", 0.85);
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

double NordicHullSurveyorRater::rateDiscountForPeril(const NordicHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SURVEYOR.DISCOUNTFORPERIL", 0.95);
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

}  // namespace qnm::pricing
