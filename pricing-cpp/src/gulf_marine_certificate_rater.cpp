// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineCertificateRater::GulfMarineCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine certificate");
    }
}

double GulfMarineCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineCertificateRater::baseRate(const GulfMarineCertificateInput& in) const {
    const double rate = lookup("GULF_MARINE_CERTIFICATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfMarineCertificateRater::validate(const GulfMarineCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double GulfMarineCertificateRater::rateLoadingForPeril(const GulfMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CERTIFICATE.LOADINGFORPERIL", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCertificateRater::rateBrokerageByRoute(const GulfMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CERTIFICATE.BROKERAGEBYROUTE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCertificateRater::rateExcessForTerm(const GulfMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CERTIFICATE.EXCESSFORTERM", 1.25);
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

double GulfMarineCertificateRater::rateCommissionByRoute(const GulfMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CERTIFICATE.COMMISSIONBYROUTE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCertificateRater::rateLevyByAge(const GulfMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CERTIFICATE.LEVYBYAGE", 1.00);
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

}  // namespace qnm::pricing
