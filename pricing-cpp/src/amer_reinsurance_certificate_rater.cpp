// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceCertificateRater::AmerReinsuranceCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance certificate");
    }
}

double AmerReinsuranceCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceCertificateRater::baseRate(const AmerReinsuranceCertificateInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerReinsuranceCertificateRater::validate(const AmerReinsuranceCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerReinsuranceCertificateRater::rateSurchargeByClass(const AmerReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CERTIFICATE.SURCHARGEBYCLASS", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCertificateRater::rateSurchargeForTerm(const AmerReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CERTIFICATE.SURCHARGEFORTERM", 0.95);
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

double AmerReinsuranceCertificateRater::rateExcess(const AmerReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CERTIFICATE.EXCESS", 1.25);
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

double AmerReinsuranceCertificateRater::rateCommissionForTerm(const AmerReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CERTIFICATE.COMMISSIONFORTERM", 1.25);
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

double AmerReinsuranceCertificateRater::rateLevyByRoute(const AmerReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CERTIFICATE.LEVYBYROUTE", 0.95);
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

double AmerReinsuranceCertificateRater::rateReserveForTerm(const AmerReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CERTIFICATE.RESERVEFORTERM", 0.85);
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

double AmerReinsuranceCertificateRater::rateLoadingForPeril(const AmerReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CERTIFICATE.LOADINGFORPERIL", 0.95);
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

double AmerReinsuranceCertificateRater::rateCommissionForPeril(const AmerReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CERTIFICATE.COMMISSIONFORPERIL", 1.00);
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

double AmerReinsuranceCertificateRater::rateDiscountByRoute(const AmerReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CERTIFICATE.DISCOUNTBYROUTE", 0.85);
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

double AmerReinsuranceCertificateRater::rateLoadingByRoute(const AmerReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CERTIFICATE.LOADINGBYROUTE", 0.85);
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

double AmerReinsuranceCertificateRater::rateLoadingForTerm(const AmerReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CERTIFICATE.LOADINGFORTERM", 0.95);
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

}  // namespace qnm::pricing
