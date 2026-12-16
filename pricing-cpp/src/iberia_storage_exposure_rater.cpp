// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageExposureRater::IberiaStorageExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage exposure");
    }
}

double IberiaStorageExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageExposureRater::baseRate(const IberiaStorageExposureInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_EXPOSURE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaStorageExposureRater::validate(const IberiaStorageExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaStorageExposureRater::rateReserveByRoute(const IberiaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXPOSURE.RESERVEBYROUTE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageExposureRater::rateExcessByAge(const IberiaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXPOSURE.EXCESSBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageExposureRater::rateSurchargeForTerm(const IberiaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXPOSURE.SURCHARGEFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageExposureRater::rateSurcharge(const IberiaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXPOSURE.SURCHARGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageExposureRater::rateCommission(const IberiaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXPOSURE.COMMISSION", 1.25);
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

double IberiaStorageExposureRater::rateExcessByRoute(const IberiaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXPOSURE.EXCESSBYROUTE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageExposureRater::rateDiscountByClass(const IberiaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXPOSURE.DISCOUNTBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageExposureRater::rateSurchargeByAge(const IberiaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXPOSURE.SURCHARGEBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageExposureRater::rateCommissionForPeril(const IberiaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXPOSURE.COMMISSIONFORPERIL", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageExposureRater::rateLevyForTerm(const IberiaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXPOSURE.LEVYFORTERM", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageExposureRater::rateLoadingForTerm(const IberiaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXPOSURE.LOADINGFORTERM", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageExposureRater::rateLoadingByRoute(const IberiaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXPOSURE.LOADINGBYROUTE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageExposureRater::rateExcessForTerm(const IberiaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXPOSURE.EXCESSFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
