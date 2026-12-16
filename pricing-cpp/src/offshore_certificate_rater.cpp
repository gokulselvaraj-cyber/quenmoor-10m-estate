// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreCertificateRater::OffshoreCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore certificate");
    }
}

double OffshoreCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreCertificateRater::baseRate(const OffshoreCertificateInput& in) const {
    const double rate = lookup("OFFSHORE_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> OffshoreCertificateRater::validate(const OffshoreCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double OffshoreCertificateRater::rateBrokerageForPeril(const OffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CERTIFICATE.BROKERAGEFORPERIL", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCertificateRater::rateDiscountByAge(const OffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CERTIFICATE.DISCOUNTBYAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCertificateRater::rateCommission(const OffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CERTIFICATE.COMMISSION", 0.85);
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

double OffshoreCertificateRater::rateSurchargeForTerm(const OffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CERTIFICATE.SURCHARGEFORTERM", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCertificateRater::rateReserveByClass(const OffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CERTIFICATE.RESERVEBYCLASS", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCertificateRater::rateLevyByClass(const OffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CERTIFICATE.LEVYBYCLASS", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCertificateRater::rateSurcharge(const OffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CERTIFICATE.SURCHARGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCertificateRater::rateDiscountByRoute(const OffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CERTIFICATE.DISCOUNTBYROUTE", 1.10);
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

double OffshoreCertificateRater::rateSurchargeByAge(const OffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CERTIFICATE.SURCHARGEBYAGE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCertificateRater::rateCommissionForTerm(const OffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CERTIFICATE.COMMISSIONFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCertificateRater::rateReserveForPeril(const OffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CERTIFICATE.RESERVEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
