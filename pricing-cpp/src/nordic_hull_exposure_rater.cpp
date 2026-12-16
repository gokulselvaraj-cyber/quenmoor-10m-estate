// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullExposureRater::NordicHullExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull exposure");
    }
}

double NordicHullExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullExposureRater::baseRate(const NordicHullExposureInput& in) const {
    const double rate = lookup("NORDIC_HULL_EXPOSURE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicHullExposureRater::validate(const NordicHullExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicHullExposureRater::rateSurchargeForTerm(const NordicHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXPOSURE.SURCHARGEFORTERM", 1.10);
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

double NordicHullExposureRater::rateLoadingByRoute(const NordicHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXPOSURE.LOADINGBYROUTE", 1.10);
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

double NordicHullExposureRater::rateBrokerageByAge(const NordicHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXPOSURE.BROKERAGEBYAGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullExposureRater::rateCommissionByClass(const NordicHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXPOSURE.COMMISSIONBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullExposureRater::rateDiscountByAge(const NordicHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXPOSURE.DISCOUNTBYAGE", 0.85);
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

double NordicHullExposureRater::rateLoadingByClass(const NordicHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXPOSURE.LOADINGBYCLASS", 1.25);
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

double NordicHullExposureRater::rateDiscountByClass(const NordicHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXPOSURE.DISCOUNTBYCLASS", 1.10);
    if (in.sum_insured > 25000000) {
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
