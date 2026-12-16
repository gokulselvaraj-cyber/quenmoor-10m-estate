// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageInstalmentRater::ApacStorageInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage instalment");
    }
}

double ApacStorageInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageInstalmentRater::baseRate(const ApacStorageInstalmentInput& in) const {
    const double rate = lookup("APAC_STORAGE_INSTALMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacStorageInstalmentRater::validate(const ApacStorageInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacStorageInstalmentRater::rateDiscountByAge(const ApacStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSTALMENT.DISCOUNTBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInstalmentRater::rateLevyByClass(const ApacStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSTALMENT.LEVYBYCLASS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInstalmentRater::rateDiscountForPeril(const ApacStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSTALMENT.DISCOUNTFORPERIL", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInstalmentRater::rateReserve(const ApacStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSTALMENT.RESERVE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInstalmentRater::rateLoadingByAge(const ApacStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSTALMENT.LOADINGBYAGE", 0.95);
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

double ApacStorageInstalmentRater::rateLoadingForPeril(const ApacStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSTALMENT.LOADINGFORPERIL", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInstalmentRater::rateSurchargeByAge(const ApacStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSTALMENT.SURCHARGEBYAGE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInstalmentRater::rateReserveForTerm(const ApacStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSTALMENT.RESERVEFORTERM", 1.10);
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

double ApacStorageInstalmentRater::rateCommissionByRoute(const ApacStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSTALMENT.COMMISSIONBYROUTE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInstalmentRater::rateLoading(const ApacStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSTALMENT.LOADING", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
