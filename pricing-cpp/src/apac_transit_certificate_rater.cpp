// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitCertificateRater::ApacTransitCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit certificate");
    }
}

double ApacTransitCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitCertificateRater::baseRate(const ApacTransitCertificateInput& in) const {
    const double rate = lookup("APAC_TRANSIT_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacTransitCertificateRater::validate(const ApacTransitCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacTransitCertificateRater::rateExcessByAge(const ApacTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CERTIFICATE.EXCESSBYAGE", 1.10);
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

double ApacTransitCertificateRater::rateReserveByClass(const ApacTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CERTIFICATE.RESERVEBYCLASS", 1.00);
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

double ApacTransitCertificateRater::rateExcessByRoute(const ApacTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CERTIFICATE.EXCESSBYROUTE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCertificateRater::rateExcessForTerm(const ApacTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CERTIFICATE.EXCESSFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCertificateRater::rateCommissionByAge(const ApacTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CERTIFICATE.COMMISSIONBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCertificateRater::rateDiscountByAge(const ApacTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CERTIFICATE.DISCOUNTBYAGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCertificateRater::rateLoadingForPeril(const ApacTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CERTIFICATE.LOADINGFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCertificateRater::rateCommissionForPeril(const ApacTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CERTIFICATE.COMMISSIONFORPERIL", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
