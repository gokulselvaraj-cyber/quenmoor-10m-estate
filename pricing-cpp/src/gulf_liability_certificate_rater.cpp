// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityCertificateRater::GulfLiabilityCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability certificate");
    }
}

double GulfLiabilityCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityCertificateRater::baseRate(const GulfLiabilityCertificateInput& in) const {
    const double rate = lookup("GULF_LIABILITY_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfLiabilityCertificateRater::validate(const GulfLiabilityCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfLiabilityCertificateRater::rateLoadingByRoute(const GulfLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CERTIFICATE.LOADINGBYROUTE", 0.95);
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

double GulfLiabilityCertificateRater::rateBrokerage(const GulfLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CERTIFICATE.BROKERAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityCertificateRater::rateCommissionByAge(const GulfLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CERTIFICATE.COMMISSIONBYAGE", 0.95);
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

double GulfLiabilityCertificateRater::rateLevyForTerm(const GulfLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CERTIFICATE.LEVYFORTERM", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityCertificateRater::rateExcessForTerm(const GulfLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CERTIFICATE.EXCESSFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityCertificateRater::rateDiscountByAge(const GulfLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CERTIFICATE.DISCOUNTBYAGE", 1.10);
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

double GulfLiabilityCertificateRater::rateSurchargeForTerm(const GulfLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CERTIFICATE.SURCHARGEFORTERM", 1.10);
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

double GulfLiabilityCertificateRater::rateBrokerageByAge(const GulfLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CERTIFICATE.BROKERAGEBYAGE", 0.85);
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

double GulfLiabilityCertificateRater::rateSurchargeByClass(const GulfLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CERTIFICATE.SURCHARGEBYCLASS", 0.85);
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

double GulfLiabilityCertificateRater::rateCommissionForTerm(const GulfLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CERTIFICATE.COMMISSIONFORTERM", 0.95);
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

double GulfLiabilityCertificateRater::rateCommissionByRoute(const GulfLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CERTIFICATE.COMMISSIONBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityCertificateRater::rateExcess(const GulfLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CERTIFICATE.EXCESS", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityCertificateRater::rateBrokerageForPeril(const GulfLiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CERTIFICATE.BROKERAGEFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
