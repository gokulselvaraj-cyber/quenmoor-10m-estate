// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineSurveyorRater::ApacMarineSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine surveyor");
    }
}

double ApacMarineSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineSurveyorRater::baseRate(const ApacMarineSurveyorInput& in) const {
    const double rate = lookup("APAC_MARINE_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacMarineSurveyorRater::validate(const ApacMarineSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacMarineSurveyorRater::rateSurchargeForPeril(const ApacMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SURVEYOR.SURCHARGEFORPERIL", 1.00);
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

double ApacMarineSurveyorRater::rateExcessForPeril(const ApacMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SURVEYOR.EXCESSFORPERIL", 0.95);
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

double ApacMarineSurveyorRater::rateExcessForTerm(const ApacMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SURVEYOR.EXCESSFORTERM", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSurveyorRater::rateReserveByRoute(const ApacMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SURVEYOR.RESERVEBYROUTE", 0.85);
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

double ApacMarineSurveyorRater::rateLoadingForPeril(const ApacMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SURVEYOR.LOADINGFORPERIL", 0.85);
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

double ApacMarineSurveyorRater::rateBrokerageByAge(const ApacMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SURVEYOR.BROKERAGEBYAGE", 0.95);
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

double ApacMarineSurveyorRater::rateExcessByRoute(const ApacMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SURVEYOR.EXCESSBYROUTE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSurveyorRater::rateCommissionByClass(const ApacMarineSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SURVEYOR.COMMISSIONBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
