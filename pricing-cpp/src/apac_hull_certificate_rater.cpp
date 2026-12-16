// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullCertificateRater::ApacHullCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull certificate");
    }
}

double ApacHullCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullCertificateRater::baseRate(const ApacHullCertificateInput& in) const {
    const double rate = lookup("APAC_HULL_CERTIFICATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacHullCertificateRater::validate(const ApacHullCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacHullCertificateRater::rateCommissionByClass(const ApacHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CERTIFICATE.COMMISSIONBYCLASS", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCertificateRater::rateLoadingByAge(const ApacHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CERTIFICATE.LOADINGBYAGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCertificateRater::rateCommissionForPeril(const ApacHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CERTIFICATE.COMMISSIONFORPERIL", 0.85);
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

double ApacHullCertificateRater::rateLevyByRoute(const ApacHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CERTIFICATE.LEVYBYROUTE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCertificateRater::rateBrokerageByClass(const ApacHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CERTIFICATE.BROKERAGEBYCLASS", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCertificateRater::rateBrokerageByAge(const ApacHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CERTIFICATE.BROKERAGEBYAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCertificateRater::rateDiscountByRoute(const ApacHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CERTIFICATE.DISCOUNTBYROUTE", 0.85);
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

double ApacHullCertificateRater::rateBrokerageByRoute(const ApacHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CERTIFICATE.BROKERAGEBYROUTE", 0.85);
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

double ApacHullCertificateRater::rateExcess(const ApacHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CERTIFICATE.EXCESS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCertificateRater::rateLoadingByClass(const ApacHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CERTIFICATE.LOADINGBYCLASS", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCertificateRater::rateLevyByClass(const ApacHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CERTIFICATE.LEVYBYCLASS", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
