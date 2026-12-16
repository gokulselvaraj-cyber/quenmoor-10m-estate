// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectCertificateRater::IberiaProjectCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project certificate");
    }
}

double IberiaProjectCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectCertificateRater::baseRate(const IberiaProjectCertificateInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_CERTIFICATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaProjectCertificateRater::validate(const IberiaProjectCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaProjectCertificateRater::rateLevy(const IberiaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CERTIFICATE.LEVY", 1.10);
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

double IberiaProjectCertificateRater::rateExcessForTerm(const IberiaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CERTIFICATE.EXCESSFORTERM", 0.95);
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

double IberiaProjectCertificateRater::rateCommission(const IberiaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CERTIFICATE.COMMISSION", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCertificateRater::rateLoadingByRoute(const IberiaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CERTIFICATE.LOADINGBYROUTE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCertificateRater::rateReserveByAge(const IberiaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CERTIFICATE.RESERVEBYAGE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCertificateRater::rateReserveForTerm(const IberiaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CERTIFICATE.RESERVEFORTERM", 0.95);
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

double IberiaProjectCertificateRater::rateSurchargeByClass(const IberiaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CERTIFICATE.SURCHARGEBYCLASS", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
