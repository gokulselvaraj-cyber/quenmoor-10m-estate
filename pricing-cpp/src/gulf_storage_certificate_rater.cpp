// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageCertificateRater::GulfStorageCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage certificate");
    }
}

double GulfStorageCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageCertificateRater::baseRate(const GulfStorageCertificateInput& in) const {
    const double rate = lookup("GULF_STORAGE_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfStorageCertificateRater::validate(const GulfStorageCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double GulfStorageCertificateRater::rateLoadingByAge(const GulfStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CERTIFICATE.LOADINGBYAGE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageCertificateRater::rateLevyByClass(const GulfStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CERTIFICATE.LEVYBYCLASS", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageCertificateRater::rateLevyForPeril(const GulfStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CERTIFICATE.LEVYFORPERIL", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageCertificateRater::rateLevyByRoute(const GulfStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CERTIFICATE.LEVYBYROUTE", 0.95);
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

double GulfStorageCertificateRater::rateLoadingByRoute(const GulfStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CERTIFICATE.LOADINGBYROUTE", 0.85);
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

double GulfStorageCertificateRater::rateCommissionForTerm(const GulfStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CERTIFICATE.COMMISSIONFORTERM", 1.25);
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

double GulfStorageCertificateRater::rateExcessByClass(const GulfStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CERTIFICATE.EXCESSBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageCertificateRater::rateCommissionByAge(const GulfStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CERTIFICATE.COMMISSIONBYAGE", 0.85);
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

double GulfStorageCertificateRater::rateReserveByRoute(const GulfStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CERTIFICATE.RESERVEBYROUTE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageCertificateRater::rateDiscountForPeril(const GulfStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CERTIFICATE.DISCOUNTFORPERIL", 0.95);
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

}  // namespace qnm::pricing
