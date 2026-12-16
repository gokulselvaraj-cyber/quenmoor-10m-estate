// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoCertificateRater::EmeaCargoCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo certificate");
    }
}

double EmeaCargoCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoCertificateRater::baseRate(const EmeaCargoCertificateInput& in) const {
    const double rate = lookup("EMEA_CARGO_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaCargoCertificateRater::validate(const EmeaCargoCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaCargoCertificateRater::rateSurchargeByRoute(const EmeaCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CERTIFICATE.SURCHARGEBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCertificateRater::rateLoadingByClass(const EmeaCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CERTIFICATE.LOADINGBYCLASS", 1.10);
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

double EmeaCargoCertificateRater::rateExcessByClass(const EmeaCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CERTIFICATE.EXCESSBYCLASS", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCertificateRater::rateCommissionForTerm(const EmeaCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CERTIFICATE.COMMISSIONFORTERM", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCertificateRater::rateReserveByRoute(const EmeaCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CERTIFICATE.RESERVEBYROUTE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCertificateRater::rateLoadingForTerm(const EmeaCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CERTIFICATE.LOADINGFORTERM", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCertificateRater::rateBrokerageByAge(const EmeaCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CERTIFICATE.BROKERAGEBYAGE", 0.85);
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

double EmeaCargoCertificateRater::rateReserve(const EmeaCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CERTIFICATE.RESERVE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCertificateRater::rateLevyByClass(const EmeaCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CERTIFICATE.LEVYBYCLASS", 0.95);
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

double EmeaCargoCertificateRater::rateExcessForPeril(const EmeaCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CERTIFICATE.EXCESSFORPERIL", 1.10);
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

double EmeaCargoCertificateRater::rateSurchargeForPeril(const EmeaCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CERTIFICATE.SURCHARGEFORPERIL", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCertificateRater::rateLevyForTerm(const EmeaCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CERTIFICATE.LEVYFORTERM", 0.85);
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

}  // namespace qnm::pricing
