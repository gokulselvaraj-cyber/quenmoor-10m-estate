// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitSurveyorRater::EmeaTransitSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit surveyor");
    }
}

double EmeaTransitSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitSurveyorRater::baseRate(const EmeaTransitSurveyorInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaTransitSurveyorRater::validate(const EmeaTransitSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaTransitSurveyorRater::rateCommissionForPeril(const EmeaTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SURVEYOR.COMMISSIONFORPERIL", 1.10);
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

double EmeaTransitSurveyorRater::rateExcessByClass(const EmeaTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SURVEYOR.EXCESSBYCLASS", 1.10);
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

double EmeaTransitSurveyorRater::rateLoadingByClass(const EmeaTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SURVEYOR.LOADINGBYCLASS", 1.25);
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

double EmeaTransitSurveyorRater::rateSurchargeByRoute(const EmeaTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SURVEYOR.SURCHARGEBYROUTE", 0.85);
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

double EmeaTransitSurveyorRater::rateDiscountByClass(const EmeaTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SURVEYOR.DISCOUNTBYCLASS", 0.95);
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

double EmeaTransitSurveyorRater::rateSurchargeForTerm(const EmeaTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SURVEYOR.SURCHARGEFORTERM", 0.95);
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

double EmeaTransitSurveyorRater::rateSurcharge(const EmeaTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SURVEYOR.SURCHARGE", 1.10);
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

double EmeaTransitSurveyorRater::rateLevy(const EmeaTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SURVEYOR.LEVY", 1.10);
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
