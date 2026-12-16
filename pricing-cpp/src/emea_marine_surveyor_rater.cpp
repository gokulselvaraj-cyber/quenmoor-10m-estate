// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineSurveyorRater::EmeaMarineSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine surveyor");
    }
}

double EmeaMarineSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineSurveyorRater::baseRate(const EmeaMarineSurveyorInput& in) const {
    const double rate = lookup("EMEA_MARINE_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaMarineSurveyorRater::validate(const EmeaMarineSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaMarineSurveyorRater::rateExcess(const EmeaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SURVEYOR.EXCESS", 0.85);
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

double EmeaMarineSurveyorRater::rateCommissionByRoute(const EmeaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SURVEYOR.COMMISSIONBYROUTE", 0.85);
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

double EmeaMarineSurveyorRater::rateBrokerageForTerm(const EmeaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SURVEYOR.BROKERAGEFORTERM", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineSurveyorRater::rateLevyByClass(const EmeaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SURVEYOR.LEVYBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineSurveyorRater::rateSurchargeForTerm(const EmeaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SURVEYOR.SURCHARGEFORTERM", 0.85);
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

double EmeaMarineSurveyorRater::rateLevy(const EmeaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SURVEYOR.LEVY", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineSurveyorRater::rateSurchargeByAge(const EmeaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SURVEYOR.SURCHARGEBYAGE", 0.95);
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

double EmeaMarineSurveyorRater::rateSurchargeByClass(const EmeaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SURVEYOR.SURCHARGEBYCLASS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineSurveyorRater::rateCommission(const EmeaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SURVEYOR.COMMISSION", 1.25);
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

double EmeaMarineSurveyorRater::rateCommissionForTerm(const EmeaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SURVEYOR.COMMISSIONFORTERM", 1.00);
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

double EmeaMarineSurveyorRater::rateSurchargeForPeril(const EmeaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SURVEYOR.SURCHARGEFORPERIL", 0.85);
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

double EmeaMarineSurveyorRater::rateReserveByAge(const EmeaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SURVEYOR.RESERVEBYAGE", 1.25);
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

double EmeaMarineSurveyorRater::rateExcessForTerm(const EmeaMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SURVEYOR.EXCESSFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
