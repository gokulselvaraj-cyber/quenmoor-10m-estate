// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerCertificateRater::IberiaBrokerCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker certificate");
    }
}

double IberiaBrokerCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerCertificateRater::baseRate(const IberiaBrokerCertificateInput& in) const {
    const double rate = lookup("IBERIA_BROKER_CERTIFICATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaBrokerCertificateRater::validate(const IberiaBrokerCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaBrokerCertificateRater::rateLevyForTerm(const IberiaBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CERTIFICATE.LEVYFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCertificateRater::rateDiscount(const IberiaBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CERTIFICATE.DISCOUNT", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCertificateRater::rateSurchargeByRoute(const IberiaBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CERTIFICATE.SURCHARGEBYROUTE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCertificateRater::rateExcess(const IberiaBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CERTIFICATE.EXCESS", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCertificateRater::rateCommissionByRoute(const IberiaBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CERTIFICATE.COMMISSIONBYROUTE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCertificateRater::rateLoadingForTerm(const IberiaBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CERTIFICATE.LOADINGFORTERM", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCertificateRater::rateReserveForTerm(const IberiaBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CERTIFICATE.RESERVEFORTERM", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCertificateRater::rateExcessForTerm(const IberiaBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CERTIFICATE.EXCESSFORTERM", 1.10);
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

double IberiaBrokerCertificateRater::rateBrokerageForPeril(const IberiaBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CERTIFICATE.BROKERAGEFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCertificateRater::rateBrokerageByRoute(const IberiaBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CERTIFICATE.BROKERAGEBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCertificateRater::rateLoadingByRoute(const IberiaBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CERTIFICATE.LOADINGBYROUTE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCertificateRater::rateExcessByAge(const IberiaBrokerCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CERTIFICATE.EXCESSBYAGE", 1.00);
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

}  // namespace qnm::pricing
