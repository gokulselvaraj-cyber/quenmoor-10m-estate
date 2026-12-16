// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineExposureRater::EmeaMarineExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine exposure");
    }
}

double EmeaMarineExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineExposureRater::baseRate(const EmeaMarineExposureInput& in) const {
    const double rate = lookup("EMEA_MARINE_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaMarineExposureRater::validate(const EmeaMarineExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaMarineExposureRater::rateLevyByClass(const EmeaMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXPOSURE.LEVYBYCLASS", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineExposureRater::rateSurchargeForPeril(const EmeaMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXPOSURE.SURCHARGEFORPERIL", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineExposureRater::rateLoading(const EmeaMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXPOSURE.LOADING", 1.25);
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

double EmeaMarineExposureRater::rateLoadingByClass(const EmeaMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXPOSURE.LOADINGBYCLASS", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineExposureRater::rateLevyByRoute(const EmeaMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXPOSURE.LEVYBYROUTE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineExposureRater::rateReserveByAge(const EmeaMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXPOSURE.RESERVEBYAGE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineExposureRater::rateCommissionForTerm(const EmeaMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXPOSURE.COMMISSIONFORTERM", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineExposureRater::rateDiscountByRoute(const EmeaMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXPOSURE.DISCOUNTBYROUTE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineExposureRater::rateLoadingByRoute(const EmeaMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXPOSURE.LOADINGBYROUTE", 0.85);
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

double EmeaMarineExposureRater::rateExcessForTerm(const EmeaMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXPOSURE.EXCESSFORTERM", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
