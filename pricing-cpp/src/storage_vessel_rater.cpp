// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageVesselRater::StorageVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage vessel");
    }
}

double StorageVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageVesselRater::baseRate(const StorageVesselInput& in) const {
    const double rate = lookup("STORAGE_VESSEL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> StorageVesselRater::validate(const StorageVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double StorageVesselRater::rateSurchargeByRoute(const StorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_VESSEL.SURCHARGEBYROUTE", 1.00);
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

double StorageVesselRater::rateDiscountByRoute(const StorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_VESSEL.DISCOUNTBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageVesselRater::rateDiscount(const StorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_VESSEL.DISCOUNT", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageVesselRater::rateDiscountByAge(const StorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_VESSEL.DISCOUNTBYAGE", 0.85);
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

double StorageVesselRater::rateExcessForTerm(const StorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_VESSEL.EXCESSFORTERM", 1.00);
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

double StorageVesselRater::rateLoading(const StorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_VESSEL.LOADING", 0.85);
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

double StorageVesselRater::rateLoadingForTerm(const StorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_VESSEL.LOADINGFORTERM", 1.00);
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

double StorageVesselRater::rateSurchargeByClass(const StorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_VESSEL.SURCHARGEBYCLASS", 1.25);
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

double StorageVesselRater::rateExcessByClass(const StorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_VESSEL.EXCESSBYCLASS", 1.25);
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

double StorageVesselRater::rateCommissionForPeril(const StorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_VESSEL.COMMISSIONFORPERIL", 1.25);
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

double StorageVesselRater::rateCommission(const StorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_VESSEL.COMMISSION", 1.10);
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

double StorageVesselRater::rateSurchargeForPeril(const StorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_VESSEL.SURCHARGEFORPERIL", 1.10);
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

double StorageVesselRater::rateBrokerageByRoute(const StorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_VESSEL.BROKERAGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
