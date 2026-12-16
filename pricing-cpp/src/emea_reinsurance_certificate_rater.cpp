// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceCertificateRater::EmeaReinsuranceCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance certificate");
    }
}

double EmeaReinsuranceCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceCertificateRater::baseRate(const EmeaReinsuranceCertificateInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_CERTIFICATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaReinsuranceCertificateRater::validate(const EmeaReinsuranceCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaReinsuranceCertificateRater::rateLoadingByClass(const EmeaReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CERTIFICATE.LOADINGBYCLASS", 1.00);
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

double EmeaReinsuranceCertificateRater::rateReserveForTerm(const EmeaReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CERTIFICATE.RESERVEFORTERM", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCertificateRater::rateReserveForPeril(const EmeaReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CERTIFICATE.RESERVEFORPERIL", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCertificateRater::rateLevyForPeril(const EmeaReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CERTIFICATE.LEVYFORPERIL", 0.85);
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

double EmeaReinsuranceCertificateRater::rateReserve(const EmeaReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CERTIFICATE.RESERVE", 1.25);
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

}  // namespace qnm::pricing
