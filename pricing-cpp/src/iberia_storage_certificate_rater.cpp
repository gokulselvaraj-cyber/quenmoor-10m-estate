// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageCertificateRater::IberiaStorageCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage certificate");
    }
}

double IberiaStorageCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageCertificateRater::baseRate(const IberiaStorageCertificateInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_CERTIFICATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaStorageCertificateRater::validate(const IberiaStorageCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaStorageCertificateRater::rateCommissionForPeril(const IberiaStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CERTIFICATE.COMMISSIONFORPERIL", 1.25);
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

double IberiaStorageCertificateRater::rateLevyForPeril(const IberiaStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CERTIFICATE.LEVYFORPERIL", 1.25);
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

double IberiaStorageCertificateRater::rateReserveByAge(const IberiaStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CERTIFICATE.RESERVEBYAGE", 1.10);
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

double IberiaStorageCertificateRater::rateBrokerageByAge(const IberiaStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CERTIFICATE.BROKERAGEBYAGE", 0.95);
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

double IberiaStorageCertificateRater::rateLevyByRoute(const IberiaStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CERTIFICATE.LEVYBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCertificateRater::rateReserveByClass(const IberiaStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CERTIFICATE.RESERVEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
