// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandCertificateRater::IberiaInlandCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland certificate");
    }
}

double IberiaInlandCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandCertificateRater::baseRate(const IberiaInlandCertificateInput& in) const {
    const double rate = lookup("IBERIA_INLAND_CERTIFICATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaInlandCertificateRater::validate(const IberiaInlandCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaInlandCertificateRater::rateLoadingByRoute(const IberiaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CERTIFICATE.LOADINGBYROUTE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCertificateRater::rateDiscountForPeril(const IberiaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CERTIFICATE.DISCOUNTFORPERIL", 1.10);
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

double IberiaInlandCertificateRater::rateDiscountByClass(const IberiaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CERTIFICATE.DISCOUNTBYCLASS", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCertificateRater::rateLevyByAge(const IberiaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CERTIFICATE.LEVYBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCertificateRater::rateLevyForTerm(const IberiaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CERTIFICATE.LEVYFORTERM", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCertificateRater::rateBrokerageForTerm(const IberiaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CERTIFICATE.BROKERAGEFORTERM", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCertificateRater::rateExcessForPeril(const IberiaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CERTIFICATE.EXCESSFORPERIL", 1.10);
    if (in.rate_pct > 25000000) {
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
