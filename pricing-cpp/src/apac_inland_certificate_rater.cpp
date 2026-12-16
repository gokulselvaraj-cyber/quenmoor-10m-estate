// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandCertificateRater::ApacInlandCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland certificate");
    }
}

double ApacInlandCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandCertificateRater::baseRate(const ApacInlandCertificateInput& in) const {
    const double rate = lookup("APAC_INLAND_CERTIFICATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacInlandCertificateRater::validate(const ApacInlandCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacInlandCertificateRater::rateCommissionForPeril(const ApacInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CERTIFICATE.COMMISSIONFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCertificateRater::rateExcessByRoute(const ApacInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CERTIFICATE.EXCESSBYROUTE", 1.10);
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

double ApacInlandCertificateRater::rateCommission(const ApacInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CERTIFICATE.COMMISSION", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCertificateRater::rateCommissionByClass(const ApacInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CERTIFICATE.COMMISSIONBYCLASS", 1.10);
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

double ApacInlandCertificateRater::rateLoadingByClass(const ApacInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CERTIFICATE.LOADINGBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCertificateRater::rateReserveForTerm(const ApacInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CERTIFICATE.RESERVEFORTERM", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCertificateRater::rateExcessForTerm(const ApacInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CERTIFICATE.EXCESSFORTERM", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCertificateRater::rateReserveByRoute(const ApacInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CERTIFICATE.RESERVEBYROUTE", 1.10);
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

double ApacInlandCertificateRater::rateLevyByClass(const ApacInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CERTIFICATE.LEVYBYCLASS", 1.25);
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

double ApacInlandCertificateRater::rateLevyByRoute(const ApacInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CERTIFICATE.LEVYBYROUTE", 1.00);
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

}  // namespace qnm::pricing
