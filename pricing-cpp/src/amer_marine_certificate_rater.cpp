// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineCertificateRater::AmerMarineCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine certificate");
    }
}

double AmerMarineCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineCertificateRater::baseRate(const AmerMarineCertificateInput& in) const {
    const double rate = lookup("AMER_MARINE_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerMarineCertificateRater::validate(const AmerMarineCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerMarineCertificateRater::rateLevyForPeril(const AmerMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CERTIFICATE.LEVYFORPERIL", 1.10);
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

double AmerMarineCertificateRater::rateLevyByClass(const AmerMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CERTIFICATE.LEVYBYCLASS", 1.00);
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

double AmerMarineCertificateRater::rateReserveForPeril(const AmerMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CERTIFICATE.RESERVEFORPERIL", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCertificateRater::rateCommissionForPeril(const AmerMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CERTIFICATE.COMMISSIONFORPERIL", 0.85);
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

double AmerMarineCertificateRater::rateExcess(const AmerMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CERTIFICATE.EXCESS", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
