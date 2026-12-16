// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerCertificateRater::NordicBrokerCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker certificate");
    }
}

double NordicBrokerCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerCertificateRater::baseRate(const NordicBrokerCertificateInput& in) const {
    const double rate = lookup("NORDIC_BROKER_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicBrokerCertificateRater::validate(const NordicBrokerCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicBrokerCertificateRater::rateLevyByClass(const NordicBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CERTIFICATE.LEVYBYCLASS", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCertificateRater::rateDiscountByAge(const NordicBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CERTIFICATE.DISCOUNTBYAGE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCertificateRater::rateReserve(const NordicBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CERTIFICATE.RESERVE", 1.10);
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

double NordicBrokerCertificateRater::rateDiscountForPeril(const NordicBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CERTIFICATE.DISCOUNTFORPERIL", 0.95);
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

double NordicBrokerCertificateRater::rateLevyByAge(const NordicBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CERTIFICATE.LEVYBYAGE", 0.95);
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

double NordicBrokerCertificateRater::rateReserveForTerm(const NordicBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CERTIFICATE.RESERVEFORTERM", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCertificateRater::rateSurchargeByClass(const NordicBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CERTIFICATE.SURCHARGEBYCLASS", 1.10);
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

double NordicBrokerCertificateRater::rateLoadingByClass(const NordicBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CERTIFICATE.LOADINGBYCLASS", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCertificateRater::rateCommissionForPeril(const NordicBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CERTIFICATE.COMMISSIONFORPERIL", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCertificateRater::rateSurchargeByRoute(const NordicBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CERTIFICATE.SURCHARGEBYROUTE", 1.00);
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

double NordicBrokerCertificateRater::rateCommissionByRoute(const NordicBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CERTIFICATE.COMMISSIONBYROUTE", 0.95);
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

}  // namespace qnm::pricing
