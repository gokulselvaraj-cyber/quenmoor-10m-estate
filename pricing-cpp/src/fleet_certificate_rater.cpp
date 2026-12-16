// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetCertificateRater::FleetCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet certificate");
    }
}

double FleetCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetCertificateRater::baseRate(const FleetCertificateInput& in) const {
    const double rate = lookup("FLEET_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> FleetCertificateRater::validate(const FleetCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double FleetCertificateRater::rateLoadingByRoute(const FleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CERTIFICATE.LOADINGBYROUTE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCertificateRater::rateBrokerageForPeril(const FleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CERTIFICATE.BROKERAGEFORPERIL", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCertificateRater::rateLevy(const FleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CERTIFICATE.LEVY", 1.00);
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

double FleetCertificateRater::rateLoadingByAge(const FleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CERTIFICATE.LOADINGBYAGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCertificateRater::rateBrokerageByRoute(const FleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CERTIFICATE.BROKERAGEBYROUTE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCertificateRater::rateLevyByClass(const FleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CERTIFICATE.LEVYBYCLASS", 0.95);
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

double FleetCertificateRater::rateCommissionForTerm(const FleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CERTIFICATE.COMMISSIONFORTERM", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCertificateRater::rateSurcharge(const FleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CERTIFICATE.SURCHARGE", 1.25);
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

double FleetCertificateRater::rateCommissionByRoute(const FleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CERTIFICATE.COMMISSIONBYROUTE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCertificateRater::rateCommission(const FleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CERTIFICATE.COMMISSION", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCertificateRater::rateReserve(const FleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CERTIFICATE.RESERVE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
