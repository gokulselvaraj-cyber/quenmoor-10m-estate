// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitCertificateRater::EmeaTransitCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit certificate");
    }
}

double EmeaTransitCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitCertificateRater::baseRate(const EmeaTransitCertificateInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaTransitCertificateRater::validate(const EmeaTransitCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaTransitCertificateRater::rateLoading(const EmeaTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CERTIFICATE.LOADING", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCertificateRater::rateDiscount(const EmeaTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CERTIFICATE.DISCOUNT", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCertificateRater::rateCommission(const EmeaTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CERTIFICATE.COMMISSION", 1.00);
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

double EmeaTransitCertificateRater::rateSurcharge(const EmeaTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CERTIFICATE.SURCHARGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCertificateRater::rateReserveByClass(const EmeaTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CERTIFICATE.RESERVEBYCLASS", 1.00);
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

double EmeaTransitCertificateRater::rateExcessByClass(const EmeaTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CERTIFICATE.EXCESSBYCLASS", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCertificateRater::rateLoadingForTerm(const EmeaTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CERTIFICATE.LOADINGFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCertificateRater::rateExcessForPeril(const EmeaTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CERTIFICATE.EXCESSFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCertificateRater::rateLevyByAge(const EmeaTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CERTIFICATE.LEVYBYAGE", 0.85);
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

double EmeaTransitCertificateRater::rateCommissionByRoute(const EmeaTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CERTIFICATE.COMMISSIONBYROUTE", 0.95);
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

double EmeaTransitCertificateRater::rateReserveByAge(const EmeaTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CERTIFICATE.RESERVEBYAGE", 1.10);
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

}  // namespace qnm::pricing
