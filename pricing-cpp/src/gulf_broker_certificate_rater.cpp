// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerCertificateRater::GulfBrokerCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker certificate");
    }
}

double GulfBrokerCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerCertificateRater::baseRate(const GulfBrokerCertificateInput& in) const {
    const double rate = lookup("GULF_BROKER_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfBrokerCertificateRater::validate(const GulfBrokerCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double GulfBrokerCertificateRater::rateLoadingForPeril(const GulfBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CERTIFICATE.LOADINGFORPERIL", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCertificateRater::rateLevyByAge(const GulfBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CERTIFICATE.LEVYBYAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCertificateRater::rateDiscountForTerm(const GulfBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CERTIFICATE.DISCOUNTFORTERM", 1.00);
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

double GulfBrokerCertificateRater::rateLoadingForTerm(const GulfBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CERTIFICATE.LOADINGFORTERM", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCertificateRater::rateExcess(const GulfBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CERTIFICATE.EXCESS", 1.10);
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

double GulfBrokerCertificateRater::rateReserveByAge(const GulfBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CERTIFICATE.RESERVEBYAGE", 1.10);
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

double GulfBrokerCertificateRater::rateExcessByClass(const GulfBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CERTIFICATE.EXCESSBYCLASS", 1.25);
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

double GulfBrokerCertificateRater::rateSurchargeByRoute(const GulfBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CERTIFICATE.SURCHARGEBYROUTE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCertificateRater::rateBrokerage(const GulfBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CERTIFICATE.BROKERAGE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCertificateRater::rateBrokerageForPeril(const GulfBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CERTIFICATE.BROKERAGEFORPERIL", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCertificateRater::rateBrokerageForTerm(const GulfBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CERTIFICATE.BROKERAGEFORTERM", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCertificateRater::rateReserveByClass(const GulfBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CERTIFICATE.RESERVEBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCertificateRater::rateLoadingByClass(const GulfBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CERTIFICATE.LOADINGBYCLASS", 0.85);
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

}  // namespace qnm::pricing
