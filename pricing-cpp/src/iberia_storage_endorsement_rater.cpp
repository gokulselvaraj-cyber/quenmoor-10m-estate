// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageEndorsementRater::IberiaStorageEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage endorsement");
    }
}

double IberiaStorageEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageEndorsementRater::baseRate(const IberiaStorageEndorsementInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_ENDORSEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaStorageEndorsementRater::validate(const IberiaStorageEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaStorageEndorsementRater::rateBrokerageByClass(const IberiaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ENDORSEMENT.BROKERAGEBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageEndorsementRater::rateExcess(const IberiaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ENDORSEMENT.EXCESS", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageEndorsementRater::rateCommissionByClass(const IberiaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ENDORSEMENT.COMMISSIONBYCLASS", 1.00);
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

double IberiaStorageEndorsementRater::rateCommission(const IberiaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ENDORSEMENT.COMMISSION", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageEndorsementRater::rateLoadingForTerm(const IberiaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ENDORSEMENT.LOADINGFORTERM", 1.00);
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

double IberiaStorageEndorsementRater::rateBrokerageByRoute(const IberiaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ENDORSEMENT.BROKERAGEBYROUTE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageEndorsementRater::rateSurchargeForPeril(const IberiaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ENDORSEMENT.SURCHARGEFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
