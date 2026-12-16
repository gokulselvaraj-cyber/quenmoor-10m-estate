// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageExposureRater::AmerStorageExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage exposure");
    }
}

double AmerStorageExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageExposureRater::baseRate(const AmerStorageExposureInput& in) const {
    const double rate = lookup("AMER_STORAGE_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerStorageExposureRater::validate(const AmerStorageExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerStorageExposureRater::rateCommissionByRoute(const AmerStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXPOSURE.COMMISSIONBYROUTE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageExposureRater::rateLevyForPeril(const AmerStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXPOSURE.LEVYFORPERIL", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageExposureRater::rateDiscount(const AmerStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXPOSURE.DISCOUNT", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageExposureRater::rateBrokerage(const AmerStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXPOSURE.BROKERAGE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageExposureRater::rateReserveByClass(const AmerStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXPOSURE.RESERVEBYCLASS", 0.85);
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

double AmerStorageExposureRater::rateReserveForTerm(const AmerStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXPOSURE.RESERVEFORTERM", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageExposureRater::rateExcessByClass(const AmerStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXPOSURE.EXCESSBYCLASS", 1.00);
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

double AmerStorageExposureRater::rateSurchargeForTerm(const AmerStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXPOSURE.SURCHARGEFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageExposureRater::rateDiscountForTerm(const AmerStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_EXPOSURE.DISCOUNTFORTERM", 1.25);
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

}  // namespace qnm::pricing
