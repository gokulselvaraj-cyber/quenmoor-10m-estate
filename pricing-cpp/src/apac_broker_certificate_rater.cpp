// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerCertificateRater::ApacBrokerCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker certificate");
    }
}

double ApacBrokerCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerCertificateRater::baseRate(const ApacBrokerCertificateInput& in) const {
    const double rate = lookup("APAC_BROKER_CERTIFICATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacBrokerCertificateRater::validate(const ApacBrokerCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacBrokerCertificateRater::rateCommissionByRoute(const ApacBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CERTIFICATE.COMMISSIONBYROUTE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerCertificateRater::rateReserveByRoute(const ApacBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CERTIFICATE.RESERVEBYROUTE", 0.95);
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

double ApacBrokerCertificateRater::rateLevy(const ApacBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CERTIFICATE.LEVY", 1.25);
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

double ApacBrokerCertificateRater::rateLevyByRoute(const ApacBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CERTIFICATE.LEVYBYROUTE", 1.25);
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

double ApacBrokerCertificateRater::rateSurchargeForPeril(const ApacBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CERTIFICATE.SURCHARGEFORPERIL", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerCertificateRater::rateLoading(const ApacBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CERTIFICATE.LOADING", 0.95);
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

double ApacBrokerCertificateRater::rateBrokerage(const ApacBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CERTIFICATE.BROKERAGE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerCertificateRater::rateCommissionByClass(const ApacBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CERTIFICATE.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerCertificateRater::rateCommissionByAge(const ApacBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CERTIFICATE.COMMISSIONBYAGE", 1.25);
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

double ApacBrokerCertificateRater::rateReserveForTerm(const ApacBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CERTIFICATE.RESERVEFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
