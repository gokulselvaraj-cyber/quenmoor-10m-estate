// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageInstalmentRater::IberiaStorageInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage instalment");
    }
}

double IberiaStorageInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageInstalmentRater::baseRate(const IberiaStorageInstalmentInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaStorageInstalmentRater::validate(const IberiaStorageInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaStorageInstalmentRater::rateReserve(const IberiaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSTALMENT.RESERVE", 1.10);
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

double IberiaStorageInstalmentRater::rateSurchargeByClass(const IberiaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSTALMENT.SURCHARGEBYCLASS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInstalmentRater::rateDiscountForTerm(const IberiaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSTALMENT.DISCOUNTFORTERM", 1.25);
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

double IberiaStorageInstalmentRater::rateLoading(const IberiaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSTALMENT.LOADING", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInstalmentRater::rateCommissionForPeril(const IberiaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSTALMENT.COMMISSIONFORPERIL", 1.10);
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

double IberiaStorageInstalmentRater::rateCommission(const IberiaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSTALMENT.COMMISSION", 0.95);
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

double IberiaStorageInstalmentRater::rateLoadingForTerm(const IberiaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSTALMENT.LOADINGFORTERM", 1.10);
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

}  // namespace qnm::pricing
