// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageInspectionRater::NordicStorageInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage inspection");
    }
}

double NordicStorageInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageInspectionRater::baseRate(const NordicStorageInspectionInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicStorageInspectionRater::validate(const NordicStorageInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicStorageInspectionRater::rateExcess(const NordicStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSPECTION.EXCESS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInspectionRater::rateLoadingByRoute(const NordicStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSPECTION.LOADINGBYROUTE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInspectionRater::rateExcessForTerm(const NordicStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSPECTION.EXCESSFORTERM", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInspectionRater::rateBrokerageByClass(const NordicStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSPECTION.BROKERAGEBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInspectionRater::rateLoadingByAge(const NordicStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSPECTION.LOADINGBYAGE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInspectionRater::rateSurchargeForTerm(const NordicStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSPECTION.SURCHARGEFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInspectionRater::rateExcessByRoute(const NordicStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSPECTION.EXCESSBYROUTE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInspectionRater::rateLoading(const NordicStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSPECTION.LOADING", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInspectionRater::rateLevyByRoute(const NordicStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSPECTION.LEVYBYROUTE", 1.25);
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

double NordicStorageInspectionRater::rateReserveForTerm(const NordicStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSPECTION.RESERVEFORTERM", 1.25);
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

double NordicStorageInspectionRater::rateBrokerage(const NordicStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSPECTION.BROKERAGE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInspectionRater::rateDiscountForTerm(const NordicStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSPECTION.DISCOUNTFORTERM", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
