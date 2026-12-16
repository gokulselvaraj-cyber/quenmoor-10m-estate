// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullCertificateRater::EmeaHullCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull certificate");
    }
}

double EmeaHullCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullCertificateRater::baseRate(const EmeaHullCertificateInput& in) const {
    const double rate = lookup("EMEA_HULL_CERTIFICATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaHullCertificateRater::validate(const EmeaHullCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaHullCertificateRater::rateLoadingByClass(const EmeaHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CERTIFICATE.LOADINGBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCertificateRater::rateBrokerageForPeril(const EmeaHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CERTIFICATE.BROKERAGEFORPERIL", 1.00);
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

double EmeaHullCertificateRater::rateReserveByAge(const EmeaHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CERTIFICATE.RESERVEBYAGE", 1.00);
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

double EmeaHullCertificateRater::rateExcessForPeril(const EmeaHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CERTIFICATE.EXCESSFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCertificateRater::rateExcessByRoute(const EmeaHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CERTIFICATE.EXCESSBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCertificateRater::rateExcessByClass(const EmeaHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CERTIFICATE.EXCESSBYCLASS", 0.95);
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

double EmeaHullCertificateRater::rateDiscount(const EmeaHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CERTIFICATE.DISCOUNT", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCertificateRater::rateLevyForTerm(const EmeaHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CERTIFICATE.LEVYFORTERM", 1.10);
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

double EmeaHullCertificateRater::rateBrokerage(const EmeaHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CERTIFICATE.BROKERAGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
