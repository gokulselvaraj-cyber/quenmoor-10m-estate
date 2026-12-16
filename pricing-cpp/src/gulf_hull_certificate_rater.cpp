// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullCertificateRater::GulfHullCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull certificate");
    }
}

double GulfHullCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullCertificateRater::baseRate(const GulfHullCertificateInput& in) const {
    const double rate = lookup("GULF_HULL_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfHullCertificateRater::validate(const GulfHullCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double GulfHullCertificateRater::rateCommissionForTerm(const GulfHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CERTIFICATE.COMMISSIONFORTERM", 1.25);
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

double GulfHullCertificateRater::rateDiscountByRoute(const GulfHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CERTIFICATE.DISCOUNTBYROUTE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCertificateRater::rateBrokerage(const GulfHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CERTIFICATE.BROKERAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCertificateRater::rateDiscountForTerm(const GulfHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CERTIFICATE.DISCOUNTFORTERM", 1.25);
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

double GulfHullCertificateRater::rateLevyByRoute(const GulfHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CERTIFICATE.LEVYBYROUTE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCertificateRater::rateExcess(const GulfHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CERTIFICATE.EXCESS", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCertificateRater::rateLevyByClass(const GulfHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CERTIFICATE.LEVYBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCertificateRater::rateExcessByRoute(const GulfHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CERTIFICATE.EXCESSBYROUTE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCertificateRater::rateDiscountByClass(const GulfHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CERTIFICATE.DISCOUNTBYCLASS", 0.95);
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

double GulfHullCertificateRater::rateBrokerageByRoute(const GulfHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CERTIFICATE.BROKERAGEBYROUTE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullCertificateRater::rateReserveForTerm(const GulfHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CERTIFICATE.RESERVEFORTERM", 0.95);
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

}  // namespace qnm::pricing
