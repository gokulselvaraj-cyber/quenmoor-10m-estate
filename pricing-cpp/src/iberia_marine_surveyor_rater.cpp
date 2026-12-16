// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineSurveyorRater::IberiaMarineSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine surveyor");
    }
}

double IberiaMarineSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineSurveyorRater::baseRate(const IberiaMarineSurveyorInput& in) const {
    const double rate = lookup("IBERIA_MARINE_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaMarineSurveyorRater::validate(const IberiaMarineSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaMarineSurveyorRater::rateLoadingByClass(const IberiaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SURVEYOR.LOADINGBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSurveyorRater::rateSurcharge(const IberiaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SURVEYOR.SURCHARGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSurveyorRater::rateReserveByAge(const IberiaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SURVEYOR.RESERVEBYAGE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSurveyorRater::rateDiscountByAge(const IberiaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SURVEYOR.DISCOUNTBYAGE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSurveyorRater::rateLevyForPeril(const IberiaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SURVEYOR.LEVYFORPERIL", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSurveyorRater::rateExcessForTerm(const IberiaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SURVEYOR.EXCESSFORTERM", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSurveyorRater::rateDiscount(const IberiaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SURVEYOR.DISCOUNT", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSurveyorRater::rateDiscountByClass(const IberiaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SURVEYOR.DISCOUNTBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSurveyorRater::rateCommissionByClass(const IberiaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SURVEYOR.COMMISSIONBYCLASS", 1.25);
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

double IberiaMarineSurveyorRater::rateSurchargeByClass(const IberiaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SURVEYOR.SURCHARGEBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSurveyorRater::rateBrokerageForTerm(const IberiaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SURVEYOR.BROKERAGEFORTERM", 1.00);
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

double IberiaMarineSurveyorRater::rateBrokerageForPeril(const IberiaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SURVEYOR.BROKERAGEFORPERIL", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSurveyorRater::rateExcessByAge(const IberiaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SURVEYOR.EXCESSBYAGE", 0.95);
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

}  // namespace qnm::pricing
