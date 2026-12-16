// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityCertificateRater::EmeaLiabilityCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability certificate");
    }
}

double EmeaLiabilityCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityCertificateRater::baseRate(const EmeaLiabilityCertificateInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_CERTIFICATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaLiabilityCertificateRater::validate(const EmeaLiabilityCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaLiabilityCertificateRater::rateCommission(const EmeaLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CERTIFICATE.COMMISSION", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCertificateRater::rateCommissionByClass(const EmeaLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CERTIFICATE.COMMISSIONBYCLASS", 1.10);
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

double EmeaLiabilityCertificateRater::rateDiscountByRoute(const EmeaLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CERTIFICATE.DISCOUNTBYROUTE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCertificateRater::rateReserveByAge(const EmeaLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CERTIFICATE.RESERVEBYAGE", 1.00);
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

double EmeaLiabilityCertificateRater::rateSurchargeForPeril(const EmeaLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CERTIFICATE.SURCHARGEFORPERIL", 0.85);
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

double EmeaLiabilityCertificateRater::rateLoadingByClass(const EmeaLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CERTIFICATE.LOADINGBYCLASS", 0.85);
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

double EmeaLiabilityCertificateRater::rateReserve(const EmeaLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CERTIFICATE.RESERVE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCertificateRater::rateLevyByAge(const EmeaLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CERTIFICATE.LEVYBYAGE", 1.00);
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
