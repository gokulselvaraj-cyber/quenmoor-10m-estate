// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectCertificateRater::ProjectCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project certificate");
    }
}

double ProjectCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectCertificateRater::baseRate(const ProjectCertificateInput& in) const {
    const double rate = lookup("PROJECT_CERTIFICATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ProjectCertificateRater::validate(const ProjectCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ProjectCertificateRater::rateCommissionByClass(const ProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CERTIFICATE.COMMISSIONBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCertificateRater::rateCommissionByRoute(const ProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CERTIFICATE.COMMISSIONBYROUTE", 0.95);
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

double ProjectCertificateRater::rateSurchargeByAge(const ProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CERTIFICATE.SURCHARGEBYAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCertificateRater::rateLevyByClass(const ProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CERTIFICATE.LEVYBYCLASS", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCertificateRater::rateReserve(const ProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CERTIFICATE.RESERVE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
