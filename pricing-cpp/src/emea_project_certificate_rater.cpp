// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectCertificateRater::EmeaProjectCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project certificate");
    }
}

double EmeaProjectCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectCertificateRater::baseRate(const EmeaProjectCertificateInput& in) const {
    const double rate = lookup("EMEA_PROJECT_CERTIFICATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaProjectCertificateRater::validate(const EmeaProjectCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaProjectCertificateRater::rateLoadingByRoute(const EmeaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CERTIFICATE.LOADINGBYROUTE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCertificateRater::rateDiscount(const EmeaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CERTIFICATE.DISCOUNT", 0.85);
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

double EmeaProjectCertificateRater::rateBrokerageByClass(const EmeaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CERTIFICATE.BROKERAGEBYCLASS", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCertificateRater::rateCommissionForTerm(const EmeaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CERTIFICATE.COMMISSIONFORTERM", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCertificateRater::rateSurchargeByRoute(const EmeaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CERTIFICATE.SURCHARGEBYROUTE", 1.00);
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

double EmeaProjectCertificateRater::rateLevyForPeril(const EmeaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CERTIFICATE.LEVYFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCertificateRater::rateExcessByClass(const EmeaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CERTIFICATE.EXCESSBYCLASS", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCertificateRater::rateCommission(const EmeaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CERTIFICATE.COMMISSION", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCertificateRater::rateLevyByRoute(const EmeaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CERTIFICATE.LEVYBYROUTE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCertificateRater::rateSurchargeByClass(const EmeaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CERTIFICATE.SURCHARGEBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCertificateRater::rateDiscountByClass(const EmeaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CERTIFICATE.DISCOUNTBYCLASS", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCertificateRater::rateReserve(const EmeaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CERTIFICATE.RESERVE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCertificateRater::rateLevyForTerm(const EmeaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CERTIFICATE.LEVYFORTERM", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCertificateRater::rateDiscountForPeril(const EmeaProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CERTIFICATE.DISCOUNTFORPERIL", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
