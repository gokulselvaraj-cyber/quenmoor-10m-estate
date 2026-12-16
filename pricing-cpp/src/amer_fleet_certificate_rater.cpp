// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetCertificateRater::AmerFleetCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet certificate");
    }
}

double AmerFleetCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetCertificateRater::baseRate(const AmerFleetCertificateInput& in) const {
    const double rate = lookup("AMER_FLEET_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerFleetCertificateRater::validate(const AmerFleetCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerFleetCertificateRater::rateBrokerageByClass(const AmerFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CERTIFICATE.BROKERAGEBYCLASS", 0.85);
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

double AmerFleetCertificateRater::rateCommissionByClass(const AmerFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CERTIFICATE.COMMISSIONBYCLASS", 0.95);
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

double AmerFleetCertificateRater::rateReserveByRoute(const AmerFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CERTIFICATE.RESERVEBYROUTE", 0.95);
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

double AmerFleetCertificateRater::rateBrokerageByAge(const AmerFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CERTIFICATE.BROKERAGEBYAGE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCertificateRater::rateDiscountByClass(const AmerFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CERTIFICATE.DISCOUNTBYCLASS", 0.95);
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

double AmerFleetCertificateRater::rateDiscountByAge(const AmerFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CERTIFICATE.DISCOUNTBYAGE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCertificateRater::rateReserve(const AmerFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CERTIFICATE.RESERVE", 1.25);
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

double AmerFleetCertificateRater::rateBrokerageByRoute(const AmerFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CERTIFICATE.BROKERAGEBYROUTE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
