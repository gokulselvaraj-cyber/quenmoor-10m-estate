// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceCertificateRater::ApacReinsuranceCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance certificate");
    }
}

double ApacReinsuranceCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceCertificateRater::baseRate(const ApacReinsuranceCertificateInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_CERTIFICATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacReinsuranceCertificateRater::validate(const ApacReinsuranceCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacReinsuranceCertificateRater::rateDiscountByRoute(const ApacReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CERTIFICATE.DISCOUNTBYROUTE", 0.95);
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

double ApacReinsuranceCertificateRater::rateLevyForTerm(const ApacReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CERTIFICATE.LEVYFORTERM", 0.95);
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

double ApacReinsuranceCertificateRater::rateLoadingByAge(const ApacReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CERTIFICATE.LOADINGBYAGE", 1.00);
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

double ApacReinsuranceCertificateRater::rateExcessForTerm(const ApacReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CERTIFICATE.EXCESSFORTERM", 1.25);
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

double ApacReinsuranceCertificateRater::rateCommissionByClass(const ApacReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CERTIFICATE.COMMISSIONBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCertificateRater::rateCommissionByRoute(const ApacReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CERTIFICATE.COMMISSIONBYROUTE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCertificateRater::rateBrokerageByClass(const ApacReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CERTIFICATE.BROKERAGEBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCertificateRater::rateExcessByClass(const ApacReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CERTIFICATE.EXCESSBYCLASS", 1.10);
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

double ApacReinsuranceCertificateRater::rateLevyByRoute(const ApacReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CERTIFICATE.LEVYBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCertificateRater::rateReserveForPeril(const ApacReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CERTIFICATE.RESERVEFORPERIL", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCertificateRater::rateReserveByClass(const ApacReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CERTIFICATE.RESERVEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
