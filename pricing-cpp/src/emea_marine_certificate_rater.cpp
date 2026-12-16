// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineCertificateRater::EmeaMarineCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine certificate");
    }
}

double EmeaMarineCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineCertificateRater::baseRate(const EmeaMarineCertificateInput& in) const {
    const double rate = lookup("EMEA_MARINE_CERTIFICATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaMarineCertificateRater::validate(const EmeaMarineCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaMarineCertificateRater::rateBrokerageByAge(const EmeaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CERTIFICATE.BROKERAGEBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCertificateRater::rateCommission(const EmeaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CERTIFICATE.COMMISSION", 1.00);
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

double EmeaMarineCertificateRater::rateLoadingByRoute(const EmeaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CERTIFICATE.LOADINGBYROUTE", 1.25);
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

double EmeaMarineCertificateRater::rateCommissionForPeril(const EmeaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CERTIFICATE.COMMISSIONFORPERIL", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCertificateRater::rateLoadingForPeril(const EmeaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CERTIFICATE.LOADINGFORPERIL", 0.85);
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

double EmeaMarineCertificateRater::rateCommissionForTerm(const EmeaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CERTIFICATE.COMMISSIONFORTERM", 1.00);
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

double EmeaMarineCertificateRater::rateLoading(const EmeaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CERTIFICATE.LOADING", 1.00);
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

}  // namespace qnm::pricing
