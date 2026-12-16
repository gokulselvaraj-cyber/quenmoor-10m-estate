// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageReconciliationRater::IberiaStorageReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage reconciliation");
    }
}

double IberiaStorageReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageReconciliationRater::baseRate(const IberiaStorageReconciliationInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaStorageReconciliationRater::validate(const IberiaStorageReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double IberiaStorageReconciliationRater::rateCommissionForTerm(const IberiaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECONCILIATION.COMMISSIONFORTERM", 1.00);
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

double IberiaStorageReconciliationRater::rateReserve(const IberiaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECONCILIATION.RESERVE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageReconciliationRater::rateLoadingForTerm(const IberiaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECONCILIATION.LOADINGFORTERM", 1.25);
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

double IberiaStorageReconciliationRater::rateLoadingForPeril(const IberiaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECONCILIATION.LOADINGFORPERIL", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageReconciliationRater::rateSurchargeByRoute(const IberiaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECONCILIATION.SURCHARGEBYROUTE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageReconciliationRater::rateLevyForTerm(const IberiaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECONCILIATION.LEVYFORTERM", 1.25);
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

double IberiaStorageReconciliationRater::rateDiscount(const IberiaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECONCILIATION.DISCOUNT", 1.25);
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

double IberiaStorageReconciliationRater::rateSurchargeForPeril(const IberiaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECONCILIATION.SURCHARGEFORPERIL", 1.25);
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
