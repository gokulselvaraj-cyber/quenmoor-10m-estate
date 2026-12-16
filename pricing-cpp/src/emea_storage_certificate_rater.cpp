// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageCertificateRater::EmeaStorageCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage certificate");
    }
}

double EmeaStorageCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageCertificateRater::baseRate(const EmeaStorageCertificateInput& in) const {
    const double rate = lookup("EMEA_STORAGE_CERTIFICATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaStorageCertificateRater::validate(const EmeaStorageCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaStorageCertificateRater::rateLevyForPeril(const EmeaStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CERTIFICATE.LEVYFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCertificateRater::rateLoadingForPeril(const EmeaStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CERTIFICATE.LOADINGFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCertificateRater::rateBrokerage(const EmeaStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CERTIFICATE.BROKERAGE", 1.10);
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

double EmeaStorageCertificateRater::rateCommissionForPeril(const EmeaStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CERTIFICATE.COMMISSIONFORPERIL", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCertificateRater::rateReserveByRoute(const EmeaStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CERTIFICATE.RESERVEBYROUTE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCertificateRater::rateDiscountForTerm(const EmeaStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CERTIFICATE.DISCOUNTFORTERM", 1.00);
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

}  // namespace qnm::pricing
