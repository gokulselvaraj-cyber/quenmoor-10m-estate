// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineCertificateRater::IberiaMarineCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine certificate");
    }
}

double IberiaMarineCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineCertificateRater::baseRate(const IberiaMarineCertificateInput& in) const {
    const double rate = lookup("IBERIA_MARINE_CERTIFICATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaMarineCertificateRater::validate(const IberiaMarineCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaMarineCertificateRater::rateBrokerageForPeril(const IberiaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CERTIFICATE.BROKERAGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCertificateRater::rateDiscountByRoute(const IberiaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CERTIFICATE.DISCOUNTBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCertificateRater::rateLoadingForPeril(const IberiaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CERTIFICATE.LOADINGFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCertificateRater::rateDiscountByClass(const IberiaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CERTIFICATE.DISCOUNTBYCLASS", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCertificateRater::rateDiscountForTerm(const IberiaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CERTIFICATE.DISCOUNTFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCertificateRater::rateDiscount(const IberiaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CERTIFICATE.DISCOUNT", 0.95);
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

double IberiaMarineCertificateRater::rateBrokerageForTerm(const IberiaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CERTIFICATE.BROKERAGEFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCertificateRater::rateReserveByAge(const IberiaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CERTIFICATE.RESERVEBYAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCertificateRater::rateCommissionByRoute(const IberiaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CERTIFICATE.COMMISSIONBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCertificateRater::rateBrokerage(const IberiaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CERTIFICATE.BROKERAGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCertificateRater::rateLoadingByAge(const IberiaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CERTIFICATE.LOADINGBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCertificateRater::rateLevyByAge(const IberiaMarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CERTIFICATE.LEVYBYAGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
