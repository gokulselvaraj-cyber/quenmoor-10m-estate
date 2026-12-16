// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageBinderRater::IberiaStorageBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage binder");
    }
}

double IberiaStorageBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageBinderRater::baseRate(const IberiaStorageBinderInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaStorageBinderRater::validate(const IberiaStorageBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaStorageBinderRater::rateCommissionForPeril(const IberiaStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BINDER.COMMISSIONFORPERIL", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageBinderRater::rateDiscountByClass(const IberiaStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BINDER.DISCOUNTBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageBinderRater::rateLoadingByAge(const IberiaStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BINDER.LOADINGBYAGE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageBinderRater::rateSurchargeByRoute(const IberiaStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BINDER.SURCHARGEBYROUTE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageBinderRater::rateBrokerageByAge(const IberiaStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BINDER.BROKERAGEBYAGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageBinderRater::rateExcessByRoute(const IberiaStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BINDER.EXCESSBYROUTE", 1.25);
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

double IberiaStorageBinderRater::rateExcessByClass(const IberiaStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BINDER.EXCESSBYCLASS", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageBinderRater::rateReserveForPeril(const IberiaStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BINDER.RESERVEFORPERIL", 0.85);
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

double IberiaStorageBinderRater::rateBrokerageForTerm(const IberiaStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BINDER.BROKERAGEFORTERM", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageBinderRater::rateLevyByRoute(const IberiaStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BINDER.LEVYBYROUTE", 0.95);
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

}  // namespace qnm::pricing
