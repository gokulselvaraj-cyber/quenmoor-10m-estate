// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageExposureRater::ApacStorageExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage exposure");
    }
}

double ApacStorageExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageExposureRater::baseRate(const ApacStorageExposureInput& in) const {
    const double rate = lookup("APAC_STORAGE_EXPOSURE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacStorageExposureRater::validate(const ApacStorageExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacStorageExposureRater::rateReserveByAge(const ApacStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXPOSURE.RESERVEBYAGE", 1.25);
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

double ApacStorageExposureRater::rateDiscountByClass(const ApacStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXPOSURE.DISCOUNTBYCLASS", 0.95);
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

double ApacStorageExposureRater::rateExcessByRoute(const ApacStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXPOSURE.EXCESSBYROUTE", 1.00);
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

double ApacStorageExposureRater::rateCommissionByRoute(const ApacStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXPOSURE.COMMISSIONBYROUTE", 1.25);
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

double ApacStorageExposureRater::rateCommission(const ApacStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXPOSURE.COMMISSION", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageExposureRater::rateSurchargeForTerm(const ApacStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXPOSURE.SURCHARGEFORTERM", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageExposureRater::rateSurchargeByRoute(const ApacStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXPOSURE.SURCHARGEBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageExposureRater::rateLevyByClass(const ApacStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXPOSURE.LEVYBYCLASS", 0.95);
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

double ApacStorageExposureRater::rateExcessForPeril(const ApacStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXPOSURE.EXCESSFORPERIL", 0.85);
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

double ApacStorageExposureRater::rateSurchargeForPeril(const ApacStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXPOSURE.SURCHARGEFORPERIL", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
