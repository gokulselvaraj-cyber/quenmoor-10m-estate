// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetCertificateRater::IberiaFleetCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet certificate");
    }
}

double IberiaFleetCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetCertificateRater::baseRate(const IberiaFleetCertificateInput& in) const {
    const double rate = lookup("IBERIA_FLEET_CERTIFICATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaFleetCertificateRater::validate(const IberiaFleetCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaFleetCertificateRater::rateDiscountForPeril(const IberiaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CERTIFICATE.DISCOUNTFORPERIL", 0.85);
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

double IberiaFleetCertificateRater::rateExcessForPeril(const IberiaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CERTIFICATE.EXCESSFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCertificateRater::rateLevy(const IberiaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CERTIFICATE.LEVY", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCertificateRater::rateBrokerageForPeril(const IberiaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CERTIFICATE.BROKERAGEFORPERIL", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCertificateRater::rateCommissionByRoute(const IberiaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CERTIFICATE.COMMISSIONBYROUTE", 0.85);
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

double IberiaFleetCertificateRater::rateLevyForPeril(const IberiaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CERTIFICATE.LEVYFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCertificateRater::rateReserveForPeril(const IberiaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CERTIFICATE.RESERVEFORPERIL", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCertificateRater::rateExcessByRoute(const IberiaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CERTIFICATE.EXCESSBYROUTE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCertificateRater::rateReserveByClass(const IberiaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CERTIFICATE.RESERVEBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCertificateRater::rateCommissionForTerm(const IberiaFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CERTIFICATE.COMMISSIONFORTERM", 0.95);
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

}  // namespace qnm::pricing
