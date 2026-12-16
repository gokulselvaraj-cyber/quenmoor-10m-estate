// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitCertificateRater::AmerTransitCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit certificate");
    }
}

double AmerTransitCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitCertificateRater::baseRate(const AmerTransitCertificateInput& in) const {
    const double rate = lookup("AMER_TRANSIT_CERTIFICATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerTransitCertificateRater::validate(const AmerTransitCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double AmerTransitCertificateRater::rateDiscountForPeril(const AmerTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CERTIFICATE.DISCOUNTFORPERIL", 0.85);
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

double AmerTransitCertificateRater::rateExcess(const AmerTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CERTIFICATE.EXCESS", 0.85);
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

double AmerTransitCertificateRater::rateCommissionForTerm(const AmerTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CERTIFICATE.COMMISSIONFORTERM", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCertificateRater::rateBrokerageByAge(const AmerTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CERTIFICATE.BROKERAGEBYAGE", 1.25);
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

double AmerTransitCertificateRater::rateBrokerageByRoute(const AmerTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CERTIFICATE.BROKERAGEBYROUTE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCertificateRater::rateReserveForTerm(const AmerTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CERTIFICATE.RESERVEFORTERM", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCertificateRater::rateLevyForPeril(const AmerTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CERTIFICATE.LEVYFORPERIL", 0.95);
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

double AmerTransitCertificateRater::rateCommission(const AmerTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CERTIFICATE.COMMISSION", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCertificateRater::rateSurcharge(const AmerTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CERTIFICATE.SURCHARGE", 1.10);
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

double AmerTransitCertificateRater::rateSurchargeByClass(const AmerTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CERTIFICATE.SURCHARGEBYCLASS", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCertificateRater::rateLoadingByClass(const AmerTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CERTIFICATE.LOADINGBYCLASS", 1.25);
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

double AmerTransitCertificateRater::rateBrokerageForTerm(const AmerTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CERTIFICATE.BROKERAGEFORTERM", 1.25);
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

double AmerTransitCertificateRater::rateReserveByAge(const AmerTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CERTIFICATE.RESERVEBYAGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
