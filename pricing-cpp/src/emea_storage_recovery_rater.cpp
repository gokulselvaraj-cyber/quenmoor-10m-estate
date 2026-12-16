// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageRecoveryRater::EmeaStorageRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage recovery");
    }
}

double EmeaStorageRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageRecoveryRater::baseRate(const EmeaStorageRecoveryInput& in) const {
    const double rate = lookup("EMEA_STORAGE_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaStorageRecoveryRater::validate(const EmeaStorageRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaStorageRecoveryRater::rateCommissionByRoute(const EmeaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RECOVERY.COMMISSIONBYROUTE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRecoveryRater::rateLoadingForTerm(const EmeaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RECOVERY.LOADINGFORTERM", 1.25);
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

double EmeaStorageRecoveryRater::rateLevyByRoute(const EmeaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RECOVERY.LEVYBYROUTE", 0.95);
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

double EmeaStorageRecoveryRater::rateReserveForPeril(const EmeaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RECOVERY.RESERVEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
