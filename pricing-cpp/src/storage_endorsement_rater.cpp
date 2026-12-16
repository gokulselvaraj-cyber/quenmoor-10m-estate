// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageEndorsementRater::StorageEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage endorsement");
    }
}

double StorageEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageEndorsementRater::baseRate(const StorageEndorsementInput& in) const {
    const double rate = lookup("STORAGE_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> StorageEndorsementRater::validate(const StorageEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double StorageEndorsementRater::rateReserveByClass(const StorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ENDORSEMENT.RESERVEBYCLASS", 1.25);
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

double StorageEndorsementRater::rateBrokerageForPeril(const StorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ENDORSEMENT.BROKERAGEFORPERIL", 0.85);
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

double StorageEndorsementRater::rateCommissionByClass(const StorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ENDORSEMENT.COMMISSIONBYCLASS", 1.00);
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

double StorageEndorsementRater::rateCommissionByAge(const StorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ENDORSEMENT.COMMISSIONBYAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageEndorsementRater::rateExcessForTerm(const StorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ENDORSEMENT.EXCESSFORTERM", 1.00);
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

double StorageEndorsementRater::rateReserveByRoute(const StorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ENDORSEMENT.RESERVEBYROUTE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageEndorsementRater::rateDiscountByAge(const StorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ENDORSEMENT.DISCOUNTBYAGE", 0.85);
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

double StorageEndorsementRater::rateLevyByClass(const StorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ENDORSEMENT.LEVYBYCLASS", 1.25);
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

double StorageEndorsementRater::rateLoadingForPeril(const StorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ENDORSEMENT.LOADINGFORPERIL", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
