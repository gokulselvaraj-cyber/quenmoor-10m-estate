// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageExposureRater::EmeaStorageExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage exposure");
    }
}

double EmeaStorageExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageExposureRater::baseRate(const EmeaStorageExposureInput& in) const {
    const double rate = lookup("EMEA_STORAGE_EXPOSURE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaStorageExposureRater::validate(const EmeaStorageExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaStorageExposureRater::rateExcessByRoute(const EmeaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXPOSURE.EXCESSBYROUTE", 1.00);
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

double EmeaStorageExposureRater::rateSurchargeByRoute(const EmeaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXPOSURE.SURCHARGEBYROUTE", 1.10);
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

double EmeaStorageExposureRater::rateDiscountByRoute(const EmeaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXPOSURE.DISCOUNTBYROUTE", 1.10);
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

double EmeaStorageExposureRater::rateExcessByClass(const EmeaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXPOSURE.EXCESSBYCLASS", 1.00);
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

double EmeaStorageExposureRater::rateLoadingForTerm(const EmeaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXPOSURE.LOADINGFORTERM", 0.85);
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

double EmeaStorageExposureRater::rateSurchargeForPeril(const EmeaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXPOSURE.SURCHARGEFORPERIL", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageExposureRater::rateBrokerageForPeril(const EmeaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXPOSURE.BROKERAGEFORPERIL", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageExposureRater::rateLevyByRoute(const EmeaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXPOSURE.LEVYBYROUTE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageExposureRater::rateLoading(const EmeaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXPOSURE.LOADING", 0.95);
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

double EmeaStorageExposureRater::rateDiscountForPeril(const EmeaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXPOSURE.DISCOUNTFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageExposureRater::rateBrokerageByClass(const EmeaStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXPOSURE.BROKERAGEBYCLASS", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
