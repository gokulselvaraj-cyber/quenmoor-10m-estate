// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullExposureRater::EmeaHullExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull exposure");
    }
}

double EmeaHullExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullExposureRater::baseRate(const EmeaHullExposureInput& in) const {
    const double rate = lookup("EMEA_HULL_EXPOSURE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaHullExposureRater::validate(const EmeaHullExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaHullExposureRater::rateSurchargeByClass(const EmeaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXPOSURE.SURCHARGEBYCLASS", 0.95);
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

double EmeaHullExposureRater::rateReserveByAge(const EmeaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXPOSURE.RESERVEBYAGE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullExposureRater::rateCommission(const EmeaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXPOSURE.COMMISSION", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullExposureRater::rateBrokerageByAge(const EmeaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXPOSURE.BROKERAGEBYAGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullExposureRater::rateCommissionForPeril(const EmeaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXPOSURE.COMMISSIONFORPERIL", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullExposureRater::rateSurchargeForPeril(const EmeaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXPOSURE.SURCHARGEFORPERIL", 1.25);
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

double EmeaHullExposureRater::rateDiscountForPeril(const EmeaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXPOSURE.DISCOUNTFORPERIL", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullExposureRater::rateExcessForTerm(const EmeaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXPOSURE.EXCESSFORTERM", 1.10);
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

}  // namespace qnm::pricing
