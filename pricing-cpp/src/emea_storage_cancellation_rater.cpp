// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageCancellationRater::EmeaStorageCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage cancellation");
    }
}

double EmeaStorageCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageCancellationRater::baseRate(const EmeaStorageCancellationInput& in) const {
    const double rate = lookup("EMEA_STORAGE_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaStorageCancellationRater::validate(const EmeaStorageCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double EmeaStorageCancellationRater::rateLevyByAge(const EmeaStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CANCELLATION.LEVYBYAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCancellationRater::rateSurchargeForPeril(const EmeaStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CANCELLATION.SURCHARGEFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCancellationRater::rateBrokerage(const EmeaStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CANCELLATION.BROKERAGE", 0.85);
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

double EmeaStorageCancellationRater::rateSurchargeForTerm(const EmeaStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CANCELLATION.SURCHARGEFORTERM", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCancellationRater::rateBrokerageForTerm(const EmeaStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CANCELLATION.BROKERAGEFORTERM", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCancellationRater::rateReserveByAge(const EmeaStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CANCELLATION.RESERVEBYAGE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCancellationRater::rateLevyForTerm(const EmeaStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CANCELLATION.LEVYFORTERM", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCancellationRater::rateCommissionByRoute(const EmeaStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CANCELLATION.COMMISSIONBYROUTE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
