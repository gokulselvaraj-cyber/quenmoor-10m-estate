// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandCertificateRater::AmerInlandCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland certificate");
    }
}

double AmerInlandCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandCertificateRater::baseRate(const AmerInlandCertificateInput& in) const {
    const double rate = lookup("AMER_INLAND_CERTIFICATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerInlandCertificateRater::validate(const AmerInlandCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerInlandCertificateRater::rateCommissionByClass(const AmerInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CERTIFICATE.COMMISSIONBYCLASS", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCertificateRater::rateLevyByRoute(const AmerInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CERTIFICATE.LEVYBYROUTE", 0.95);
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

double AmerInlandCertificateRater::rateLoadingByRoute(const AmerInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CERTIFICATE.LOADINGBYROUTE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCertificateRater::rateBrokerageByClass(const AmerInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CERTIFICATE.BROKERAGEBYCLASS", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCertificateRater::rateExcessByRoute(const AmerInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CERTIFICATE.EXCESSBYROUTE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCertificateRater::rateDiscountByClass(const AmerInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CERTIFICATE.DISCOUNTBYCLASS", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCertificateRater::rateBrokerageByAge(const AmerInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CERTIFICATE.BROKERAGEBYAGE", 1.10);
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

double AmerInlandCertificateRater::rateSurchargeForPeril(const AmerInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CERTIFICATE.SURCHARGEFORPERIL", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCertificateRater::rateDiscountByRoute(const AmerInlandCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CERTIFICATE.DISCOUNTBYROUTE", 0.95);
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

}  // namespace qnm::pricing
