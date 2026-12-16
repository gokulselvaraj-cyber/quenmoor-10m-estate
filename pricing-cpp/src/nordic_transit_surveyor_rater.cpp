// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitSurveyorRater::NordicTransitSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit surveyor");
    }
}

double NordicTransitSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitSurveyorRater::baseRate(const NordicTransitSurveyorInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicTransitSurveyorRater::validate(const NordicTransitSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double NordicTransitSurveyorRater::rateCommission(const NordicTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SURVEYOR.COMMISSION", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSurveyorRater::rateSurchargeByAge(const NordicTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SURVEYOR.SURCHARGEBYAGE", 1.00);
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

double NordicTransitSurveyorRater::rateDiscountForTerm(const NordicTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SURVEYOR.DISCOUNTFORTERM", 0.95);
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

double NordicTransitSurveyorRater::rateExcessByRoute(const NordicTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SURVEYOR.EXCESSBYROUTE", 1.10);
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

double NordicTransitSurveyorRater::rateCommissionByRoute(const NordicTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SURVEYOR.COMMISSIONBYROUTE", 1.25);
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

}  // namespace qnm::pricing
