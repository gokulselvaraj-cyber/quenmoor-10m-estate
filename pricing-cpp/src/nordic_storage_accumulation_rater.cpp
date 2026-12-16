// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageAccumulationRater::NordicStorageAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage accumulation");
    }
}

double NordicStorageAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageAccumulationRater::baseRate(const NordicStorageAccumulationInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_ACCUMULATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicStorageAccumulationRater::validate(const NordicStorageAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double NordicStorageAccumulationRater::rateLevyForTerm(const NordicStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ACCUMULATION.LEVYFORTERM", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAccumulationRater::rateBrokerageForTerm(const NordicStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ACCUMULATION.BROKERAGEFORTERM", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAccumulationRater::rateExcessByAge(const NordicStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ACCUMULATION.EXCESSBYAGE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAccumulationRater::rateBrokerageByAge(const NordicStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ACCUMULATION.BROKERAGEBYAGE", 0.85);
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

double NordicStorageAccumulationRater::rateExcessForPeril(const NordicStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ACCUMULATION.EXCESSFORPERIL", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAccumulationRater::rateDiscountByAge(const NordicStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ACCUMULATION.DISCOUNTBYAGE", 0.95);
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

double NordicStorageAccumulationRater::rateLoadingByAge(const NordicStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ACCUMULATION.LOADINGBYAGE", 1.25);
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

double NordicStorageAccumulationRater::rateLevyForPeril(const NordicStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ACCUMULATION.LEVYFORPERIL", 0.95);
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

double NordicStorageAccumulationRater::rateSurchargeForTerm(const NordicStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ACCUMULATION.SURCHARGEFORTERM", 0.95);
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

}  // namespace qnm::pricing
