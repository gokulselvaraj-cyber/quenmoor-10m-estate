// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageBinderRater::AmerStorageBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage binder");
    }
}

double AmerStorageBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageBinderRater::baseRate(const AmerStorageBinderInput& in) const {
    const double rate = lookup("AMER_STORAGE_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerStorageBinderRater::validate(const AmerStorageBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerStorageBinderRater::rateLevyByRoute(const AmerStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BINDER.LEVYBYROUTE", 1.10);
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

double AmerStorageBinderRater::rateExcessForPeril(const AmerStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BINDER.EXCESSFORPERIL", 0.95);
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

double AmerStorageBinderRater::rateCommissionByAge(const AmerStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BINDER.COMMISSIONBYAGE", 0.95);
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

double AmerStorageBinderRater::rateCommissionByClass(const AmerStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BINDER.COMMISSIONBYCLASS", 1.00);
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

double AmerStorageBinderRater::rateLoadingByAge(const AmerStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BINDER.LOADINGBYAGE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageBinderRater::rateExcessForTerm(const AmerStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BINDER.EXCESSFORTERM", 1.25);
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

double AmerStorageBinderRater::rateLevyForPeril(const AmerStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BINDER.LEVYFORPERIL", 1.10);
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

double AmerStorageBinderRater::rateCommission(const AmerStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BINDER.COMMISSION", 1.10);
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

double AmerStorageBinderRater::rateSurchargeByRoute(const AmerStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BINDER.SURCHARGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
