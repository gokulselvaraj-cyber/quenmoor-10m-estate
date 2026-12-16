// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageBinderRater::ApacStorageBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage binder");
    }
}

double ApacStorageBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageBinderRater::baseRate(const ApacStorageBinderInput& in) const {
    const double rate = lookup("APAC_STORAGE_BINDER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacStorageBinderRater::validate(const ApacStorageBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacStorageBinderRater::rateLoadingForTerm(const ApacStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BINDER.LOADINGFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBinderRater::rateSurchargeByAge(const ApacStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BINDER.SURCHARGEBYAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBinderRater::rateCommissionByClass(const ApacStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BINDER.COMMISSIONBYCLASS", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBinderRater::rateDiscountForTerm(const ApacStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BINDER.DISCOUNTFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBinderRater::rateCommissionByAge(const ApacStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BINDER.COMMISSIONBYAGE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBinderRater::rateBrokerageForTerm(const ApacStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BINDER.BROKERAGEFORTERM", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBinderRater::rateLevyForTerm(const ApacStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BINDER.LEVYFORTERM", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBinderRater::rateReserveByClass(const ApacStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BINDER.RESERVEBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBinderRater::rateExcess(const ApacStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BINDER.EXCESS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
