// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityCertificateRater::AmerLiabilityCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability certificate");
    }
}

double AmerLiabilityCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityCertificateRater::baseRate(const AmerLiabilityCertificateInput& in) const {
    const double rate = lookup("AMER_LIABILITY_CERTIFICATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerLiabilityCertificateRater::validate(const AmerLiabilityCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerLiabilityCertificateRater::rateLevyByAge(const AmerLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CERTIFICATE.LEVYBYAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCertificateRater::rateLoadingForPeril(const AmerLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CERTIFICATE.LOADINGFORPERIL", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCertificateRater::rateSurchargeByClass(const AmerLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CERTIFICATE.SURCHARGEBYCLASS", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCertificateRater::rateLoadingByAge(const AmerLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CERTIFICATE.LOADINGBYAGE", 0.85);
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

double AmerLiabilityCertificateRater::rateSurchargeByRoute(const AmerLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CERTIFICATE.SURCHARGEBYROUTE", 1.00);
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

}  // namespace qnm::pricing
