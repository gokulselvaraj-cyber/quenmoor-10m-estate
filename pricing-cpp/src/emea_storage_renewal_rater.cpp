// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageRenewalRater::EmeaStorageRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage renewal");
    }
}

double EmeaStorageRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageRenewalRater::baseRate(const EmeaStorageRenewalInput& in) const {
    const double rate = lookup("EMEA_STORAGE_RENEWAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaStorageRenewalRater::validate(const EmeaStorageRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double EmeaStorageRenewalRater::rateReserveByAge(const EmeaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RENEWAL.RESERVEBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRenewalRater::rateBrokerageForTerm(const EmeaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RENEWAL.BROKERAGEFORTERM", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRenewalRater::rateLoadingByClass(const EmeaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RENEWAL.LOADINGBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRenewalRater::rateCommission(const EmeaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RENEWAL.COMMISSION", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRenewalRater::rateLoadingForTerm(const EmeaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RENEWAL.LOADINGFORTERM", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
