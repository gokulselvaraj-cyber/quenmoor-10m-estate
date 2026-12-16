// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectCertificateRater::AmerProjectCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project certificate");
    }
}

double AmerProjectCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectCertificateRater::baseRate(const AmerProjectCertificateInput& in) const {
    const double rate = lookup("AMER_PROJECT_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerProjectCertificateRater::validate(const AmerProjectCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerProjectCertificateRater::rateCommissionForTerm(const AmerProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CERTIFICATE.COMMISSIONFORTERM", 1.25);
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

double AmerProjectCertificateRater::rateReserveForTerm(const AmerProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CERTIFICATE.RESERVEFORTERM", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCertificateRater::rateLevyByAge(const AmerProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CERTIFICATE.LEVYBYAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCertificateRater::rateCommissionByClass(const AmerProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CERTIFICATE.COMMISSIONBYCLASS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCertificateRater::rateBrokerageByRoute(const AmerProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CERTIFICATE.BROKERAGEBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCertificateRater::rateExcessForTerm(const AmerProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CERTIFICATE.EXCESSFORTERM", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCertificateRater::rateSurchargeByAge(const AmerProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CERTIFICATE.SURCHARGEBYAGE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCertificateRater::rateExcessByClass(const AmerProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CERTIFICATE.EXCESSBYCLASS", 0.85);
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

double AmerProjectCertificateRater::rateDiscountByClass(const AmerProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CERTIFICATE.DISCOUNTBYCLASS", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
