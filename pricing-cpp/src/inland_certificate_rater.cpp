// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandCertificateRater::InlandCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland certificate");
    }
}

double InlandCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandCertificateRater::baseRate(const InlandCertificateInput& in) const {
    const double rate = lookup("INLAND_CERTIFICATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> InlandCertificateRater::validate(const InlandCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double InlandCertificateRater::rateLoading(const InlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CERTIFICATE.LOADING", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCertificateRater::rateLoadingByClass(const InlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CERTIFICATE.LOADINGBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCertificateRater::rateLevyByClass(const InlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CERTIFICATE.LEVYBYCLASS", 1.25);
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

double InlandCertificateRater::rateBrokerage(const InlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CERTIFICATE.BROKERAGE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCertificateRater::rateReserveForPeril(const InlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CERTIFICATE.RESERVEFORPERIL", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCertificateRater::rateLevyForPeril(const InlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CERTIFICATE.LEVYFORPERIL", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCertificateRater::rateReserveByRoute(const InlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CERTIFICATE.RESERVEBYROUTE", 0.85);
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

double InlandCertificateRater::rateDiscountByRoute(const InlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CERTIFICATE.DISCOUNTBYROUTE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
