// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectCertificateRater::NordicProjectCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project certificate");
    }
}

double NordicProjectCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectCertificateRater::baseRate(const NordicProjectCertificateInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_CERTIFICATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicProjectCertificateRater::validate(const NordicProjectCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicProjectCertificateRater::rateCommissionByClass(const NordicProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CERTIFICATE.COMMISSIONBYCLASS", 1.10);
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

double NordicProjectCertificateRater::rateDiscountForTerm(const NordicProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CERTIFICATE.DISCOUNTFORTERM", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCertificateRater::rateCommissionByAge(const NordicProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CERTIFICATE.COMMISSIONBYAGE", 1.00);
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

double NordicProjectCertificateRater::rateSurchargeForTerm(const NordicProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CERTIFICATE.SURCHARGEFORTERM", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCertificateRater::rateDiscountForPeril(const NordicProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CERTIFICATE.DISCOUNTFORPERIL", 0.95);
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

double NordicProjectCertificateRater::rateSurchargeByAge(const NordicProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CERTIFICATE.SURCHARGEBYAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCertificateRater::rateCommissionForPeril(const NordicProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CERTIFICATE.COMMISSIONFORPERIL", 0.85);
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

double NordicProjectCertificateRater::rateLevyByRoute(const NordicProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CERTIFICATE.LEVYBYROUTE", 0.95);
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

double NordicProjectCertificateRater::rateLevyByAge(const NordicProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CERTIFICATE.LEVYBYAGE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCertificateRater::rateDiscountByAge(const NordicProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CERTIFICATE.DISCOUNTBYAGE", 1.25);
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

double NordicProjectCertificateRater::rateReserveForTerm(const NordicProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CERTIFICATE.RESERVEFORTERM", 1.10);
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

double NordicProjectCertificateRater::rateLoadingByClass(const NordicProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CERTIFICATE.LOADINGBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
