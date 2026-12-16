// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageEndorsementRater::AmerStorageEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage endorsement");
    }
}

double AmerStorageEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageEndorsementRater::baseRate(const AmerStorageEndorsementInput& in) const {
    const double rate = lookup("AMER_STORAGE_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerStorageEndorsementRater::validate(const AmerStorageEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerStorageEndorsementRater::rateExcess(const AmerStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ENDORSEMENT.EXCESS", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageEndorsementRater::rateCommission(const AmerStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ENDORSEMENT.COMMISSION", 0.85);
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

double AmerStorageEndorsementRater::rateSurcharge(const AmerStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ENDORSEMENT.SURCHARGE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageEndorsementRater::rateCommissionForPeril(const AmerStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ENDORSEMENT.COMMISSIONFORPERIL", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageEndorsementRater::rateLoading(const AmerStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ENDORSEMENT.LOADING", 0.85);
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

double AmerStorageEndorsementRater::rateReserveByAge(const AmerStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ENDORSEMENT.RESERVEBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageEndorsementRater::rateLoadingForPeril(const AmerStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ENDORSEMENT.LOADINGFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageEndorsementRater::rateDiscountByAge(const AmerStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ENDORSEMENT.DISCOUNTBYAGE", 1.10);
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

double AmerStorageEndorsementRater::rateSurchargeByClass(const AmerStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ENDORSEMENT.SURCHARGEBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageEndorsementRater::rateCommissionByAge(const AmerStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ENDORSEMENT.COMMISSIONBYAGE", 1.00);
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

double AmerStorageEndorsementRater::rateExcessForPeril(const AmerStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ENDORSEMENT.EXCESSFORPERIL", 1.25);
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

double AmerStorageEndorsementRater::rateLoadingByClass(const AmerStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ENDORSEMENT.LOADINGBYCLASS", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageEndorsementRater::rateDiscountForTerm(const AmerStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ENDORSEMENT.DISCOUNTFORTERM", 1.00);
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

double AmerStorageEndorsementRater::rateDiscount(const AmerStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ENDORSEMENT.DISCOUNT", 1.25);
    if (in.reserve_amount > 50000) {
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
