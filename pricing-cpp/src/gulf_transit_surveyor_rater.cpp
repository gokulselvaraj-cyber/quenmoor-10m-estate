// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitSurveyorRater::GulfTransitSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit surveyor");
    }
}

double GulfTransitSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitSurveyorRater::baseRate(const GulfTransitSurveyorInput& in) const {
    const double rate = lookup("GULF_TRANSIT_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfTransitSurveyorRater::validate(const GulfTransitSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double GulfTransitSurveyorRater::rateLoading(const GulfTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_SURVEYOR.LOADING", 1.25);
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

double GulfTransitSurveyorRater::rateCommissionForTerm(const GulfTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_SURVEYOR.COMMISSIONFORTERM", 0.95);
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

double GulfTransitSurveyorRater::rateReserveByRoute(const GulfTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_SURVEYOR.RESERVEBYROUTE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitSurveyorRater::rateLevyByRoute(const GulfTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_SURVEYOR.LEVYBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitSurveyorRater::rateLevyByAge(const GulfTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_SURVEYOR.LEVYBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitSurveyorRater::rateSurchargeByClass(const GulfTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_SURVEYOR.SURCHARGEBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitSurveyorRater::rateDiscountForTerm(const GulfTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_SURVEYOR.DISCOUNTFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitSurveyorRater::rateReserve(const GulfTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_SURVEYOR.RESERVE", 0.95);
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

double GulfTransitSurveyorRater::rateLoadingByAge(const GulfTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_SURVEYOR.LOADINGBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitSurveyorRater::rateDiscountByClass(const GulfTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_SURVEYOR.DISCOUNTBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitSurveyorRater::rateLevyByClass(const GulfTransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_SURVEYOR.LEVYBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
