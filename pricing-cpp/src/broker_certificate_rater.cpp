// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerCertificateRater::BrokerCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker certificate");
    }
}

double BrokerCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerCertificateRater::baseRate(const BrokerCertificateInput& in) const {
    const double rate = lookup("BROKER_CERTIFICATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> BrokerCertificateRater::validate(const BrokerCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double BrokerCertificateRater::rateLevyForTerm(const BrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CERTIFICATE.LEVYFORTERM", 1.10);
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

double BrokerCertificateRater::rateDiscountForPeril(const BrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CERTIFICATE.DISCOUNTFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCertificateRater::rateExcessByClass(const BrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CERTIFICATE.EXCESSBYCLASS", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCertificateRater::rateLevy(const BrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CERTIFICATE.LEVY", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCertificateRater::rateDiscountForTerm(const BrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CERTIFICATE.DISCOUNTFORTERM", 1.10);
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

double BrokerCertificateRater::rateReserveByRoute(const BrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CERTIFICATE.RESERVEBYROUTE", 1.00);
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

double BrokerCertificateRater::rateSurcharge(const BrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CERTIFICATE.SURCHARGE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCertificateRater::rateSurchargeByRoute(const BrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CERTIFICATE.SURCHARGEBYROUTE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCertificateRater::rateBrokerageByAge(const BrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CERTIFICATE.BROKERAGEBYAGE", 1.00);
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

double BrokerCertificateRater::rateExcessForPeril(const BrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CERTIFICATE.EXCESSFORPERIL", 0.85);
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

}  // namespace qnm::pricing
