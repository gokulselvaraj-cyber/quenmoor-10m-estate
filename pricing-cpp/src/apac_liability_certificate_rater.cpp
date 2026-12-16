// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityCertificateRater::ApacLiabilityCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability certificate");
    }
}

double ApacLiabilityCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityCertificateRater::baseRate(const ApacLiabilityCertificateInput& in) const {
    const double rate = lookup("APAC_LIABILITY_CERTIFICATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacLiabilityCertificateRater::validate(const ApacLiabilityCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacLiabilityCertificateRater::rateCommissionForTerm(const ApacLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CERTIFICATE.COMMISSIONFORTERM", 0.95);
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

double ApacLiabilityCertificateRater::rateLoadingForPeril(const ApacLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CERTIFICATE.LOADINGFORPERIL", 0.85);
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

double ApacLiabilityCertificateRater::rateBrokerageForPeril(const ApacLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CERTIFICATE.BROKERAGEFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCertificateRater::rateExcessForTerm(const ApacLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CERTIFICATE.EXCESSFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCertificateRater::rateDiscountByRoute(const ApacLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CERTIFICATE.DISCOUNTBYROUTE", 1.25);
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

double ApacLiabilityCertificateRater::rateDiscountByClass(const ApacLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CERTIFICATE.DISCOUNTBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCertificateRater::rateLevyByClass(const ApacLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CERTIFICATE.LEVYBYCLASS", 1.25);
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

double ApacLiabilityCertificateRater::rateLoadingByClass(const ApacLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CERTIFICATE.LOADINGBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCertificateRater::rateLevyByRoute(const ApacLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CERTIFICATE.LEVYBYROUTE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCertificateRater::rateLevyForTerm(const ApacLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CERTIFICATE.LEVYFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCertificateRater::rateExcessByAge(const ApacLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CERTIFICATE.EXCESSBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCertificateRater::rateExcessByClass(const ApacLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CERTIFICATE.EXCESSBYCLASS", 1.00);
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

double ApacLiabilityCertificateRater::rateExcessForPeril(const ApacLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CERTIFICATE.EXCESSFORPERIL", 0.95);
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

}  // namespace qnm::pricing
