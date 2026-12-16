// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageRecoveryRater::ApacStorageRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage recovery");
    }
}

double ApacStorageRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageRecoveryRater::baseRate(const ApacStorageRecoveryInput& in) const {
    const double rate = lookup("APAC_STORAGE_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacStorageRecoveryRater::validate(const ApacStorageRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacStorageRecoveryRater::rateDiscountByClass(const ApacStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECOVERY.DISCOUNTBYCLASS", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageRecoveryRater::rateExcessForPeril(const ApacStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECOVERY.EXCESSFORPERIL", 1.25);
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

double ApacStorageRecoveryRater::rateBrokerageByAge(const ApacStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECOVERY.BROKERAGEBYAGE", 1.25);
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

double ApacStorageRecoveryRater::rateSurcharge(const ApacStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECOVERY.SURCHARGE", 0.95);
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

double ApacStorageRecoveryRater::rateLoadingForTerm(const ApacStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECOVERY.LOADINGFORTERM", 0.95);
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

double ApacStorageRecoveryRater::rateLoading(const ApacStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECOVERY.LOADING", 1.10);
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

double ApacStorageRecoveryRater::rateReserveForTerm(const ApacStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECOVERY.RESERVEFORTERM", 1.25);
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

double ApacStorageRecoveryRater::rateBrokerageForTerm(const ApacStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECOVERY.BROKERAGEFORTERM", 0.85);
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

double ApacStorageRecoveryRater::rateDiscountByAge(const ApacStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECOVERY.DISCOUNTBYAGE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
