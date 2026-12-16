// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageContainerRater::NordicStorageContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage container");
    }
}

double NordicStorageContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageContainerRater::baseRate(const NordicStorageContainerInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_CONTAINER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicStorageContainerRater::validate(const NordicStorageContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicStorageContainerRater::rateReserveForPeril(const NordicStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONTAINER.RESERVEFORPERIL", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageContainerRater::rateExcessByAge(const NordicStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONTAINER.EXCESSBYAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageContainerRater::rateCommissionForTerm(const NordicStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONTAINER.COMMISSIONFORTERM", 0.85);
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

double NordicStorageContainerRater::rateExcess(const NordicStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONTAINER.EXCESS", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageContainerRater::rateDiscountByRoute(const NordicStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONTAINER.DISCOUNTBYROUTE", 1.10);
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

double NordicStorageContainerRater::rateLoadingByAge(const NordicStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONTAINER.LOADINGBYAGE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageContainerRater::rateCommissionByRoute(const NordicStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONTAINER.COMMISSIONBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageContainerRater::rateLoadingByRoute(const NordicStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONTAINER.LOADINGBYROUTE", 0.95);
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

double NordicStorageContainerRater::rateLevyByAge(const NordicStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONTAINER.LEVYBYAGE", 1.00);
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

double NordicStorageContainerRater::rateBrokerage(const NordicStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONTAINER.BROKERAGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageContainerRater::rateLevyByRoute(const NordicStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONTAINER.LEVYBYROUTE", 1.10);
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

double NordicStorageContainerRater::rateSurchargeByClass(const NordicStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONTAINER.SURCHARGEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
