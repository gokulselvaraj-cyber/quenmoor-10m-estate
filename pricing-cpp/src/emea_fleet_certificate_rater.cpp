// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetCertificateRater::EmeaFleetCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet certificate");
    }
}

double EmeaFleetCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetCertificateRater::baseRate(const EmeaFleetCertificateInput& in) const {
    const double rate = lookup("EMEA_FLEET_CERTIFICATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaFleetCertificateRater::validate(const EmeaFleetCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaFleetCertificateRater::rateLevyByAge(const EmeaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CERTIFICATE.LEVYBYAGE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCertificateRater::rateLoadingByAge(const EmeaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CERTIFICATE.LOADINGBYAGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCertificateRater::rateLevyForTerm(const EmeaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CERTIFICATE.LEVYFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCertificateRater::rateLevyByClass(const EmeaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CERTIFICATE.LEVYBYCLASS", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCertificateRater::rateDiscountForTerm(const EmeaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CERTIFICATE.DISCOUNTFORTERM", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCertificateRater::rateSurchargeByClass(const EmeaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CERTIFICATE.SURCHARGEBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCertificateRater::rateCommissionByClass(const EmeaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CERTIFICATE.COMMISSIONBYCLASS", 1.25);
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

}  // namespace qnm::pricing
