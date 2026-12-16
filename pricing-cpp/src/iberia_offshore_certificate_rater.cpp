// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_offshore_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaOffshoreCertificateRater::IberiaOffshoreCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia offshore certificate");
    }
}

double IberiaOffshoreCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaOffshoreCertificateRater::baseRate(const IberiaOffshoreCertificateInput& in) const {
    const double rate = lookup("IBERIA_OFFSHORE_CERTIFICATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaOffshoreCertificateRater::validate(const IberiaOffshoreCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaOffshoreCertificateRater::rateExcessForTerm(const IberiaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CERTIFICATE.EXCESSFORTERM", 0.85);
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

double IberiaOffshoreCertificateRater::rateLoadingByClass(const IberiaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CERTIFICATE.LOADINGBYCLASS", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreCertificateRater::rateDiscount(const IberiaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CERTIFICATE.DISCOUNT", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreCertificateRater::rateSurchargeForTerm(const IberiaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CERTIFICATE.SURCHARGEFORTERM", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreCertificateRater::rateSurchargeForPeril(const IberiaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CERTIFICATE.SURCHARGEFORPERIL", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreCertificateRater::rateLevy(const IberiaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CERTIFICATE.LEVY", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
