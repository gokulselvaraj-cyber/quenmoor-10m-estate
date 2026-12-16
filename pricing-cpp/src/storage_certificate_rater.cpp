// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageCertificateRater::StorageCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage certificate");
    }
}

double StorageCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageCertificateRater::baseRate(const StorageCertificateInput& in) const {
    const double rate = lookup("STORAGE_CERTIFICATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> StorageCertificateRater::validate(const StorageCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double StorageCertificateRater::rateSurchargeForTerm(const StorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CERTIFICATE.SURCHARGEFORTERM", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCertificateRater::rateBrokerageByRoute(const StorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CERTIFICATE.BROKERAGEBYROUTE", 0.85);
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

double StorageCertificateRater::rateDiscountByAge(const StorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CERTIFICATE.DISCOUNTBYAGE", 0.95);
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

double StorageCertificateRater::rateExcess(const StorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CERTIFICATE.EXCESS", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCertificateRater::rateExcessForTerm(const StorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CERTIFICATE.EXCESSFORTERM", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCertificateRater::rateCommissionByAge(const StorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CERTIFICATE.COMMISSIONBYAGE", 0.85);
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

double StorageCertificateRater::rateLoadingForPeril(const StorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CERTIFICATE.LOADINGFORPERIL", 1.10);
    if (in.sum_insured > 50000) {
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
