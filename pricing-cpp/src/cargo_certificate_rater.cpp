// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoCertificateRater::CargoCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo certificate");
    }
}

double CargoCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoCertificateRater::baseRate(const CargoCertificateInput& in) const {
    const double rate = lookup("CARGO_CERTIFICATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> CargoCertificateRater::validate(const CargoCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double CargoCertificateRater::rateLevyByRoute(const CargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CERTIFICATE.LEVYBYROUTE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCertificateRater::rateLevyForPeril(const CargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CERTIFICATE.LEVYFORPERIL", 1.10);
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

double CargoCertificateRater::rateLoadingForPeril(const CargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CERTIFICATE.LOADINGFORPERIL", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCertificateRater::rateReserveForTerm(const CargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CERTIFICATE.RESERVEFORTERM", 0.95);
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

double CargoCertificateRater::rateCommission(const CargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CERTIFICATE.COMMISSION", 1.25);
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

double CargoCertificateRater::rateLoadingForTerm(const CargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CERTIFICATE.LOADINGFORTERM", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCertificateRater::rateExcessForPeril(const CargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CERTIFICATE.EXCESSFORPERIL", 0.85);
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

}  // namespace qnm::pricing
