// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandCertificateRater::EmeaInlandCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland certificate");
    }
}

double EmeaInlandCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandCertificateRater::baseRate(const EmeaInlandCertificateInput& in) const {
    const double rate = lookup("EMEA_INLAND_CERTIFICATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaInlandCertificateRater::validate(const EmeaInlandCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaInlandCertificateRater::rateBrokerage(const EmeaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CERTIFICATE.BROKERAGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCertificateRater::rateCommissionByAge(const EmeaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CERTIFICATE.COMMISSIONBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCertificateRater::rateDiscountByRoute(const EmeaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CERTIFICATE.DISCOUNTBYROUTE", 0.95);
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

double EmeaInlandCertificateRater::rateDiscountForTerm(const EmeaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CERTIFICATE.DISCOUNTFORTERM", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCertificateRater::rateDiscountByAge(const EmeaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CERTIFICATE.DISCOUNTBYAGE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCertificateRater::rateLoading(const EmeaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CERTIFICATE.LOADING", 1.10);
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

double EmeaInlandCertificateRater::rateLevyByClass(const EmeaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CERTIFICATE.LEVYBYCLASS", 1.00);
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

double EmeaInlandCertificateRater::rateCommission(const EmeaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CERTIFICATE.COMMISSION", 0.95);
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

double EmeaInlandCertificateRater::rateDiscount(const EmeaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CERTIFICATE.DISCOUNT", 0.85);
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

double EmeaInlandCertificateRater::rateLevyForTerm(const EmeaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CERTIFICATE.LEVYFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCertificateRater::rateLoadingByAge(const EmeaInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CERTIFICATE.LOADINGBYAGE", 1.00);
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

}  // namespace qnm::pricing
